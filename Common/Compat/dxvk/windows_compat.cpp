/*
**	Command & Conquer Generals Zero Hour(tm)
**	Copyright 2026 Stephan Vedder
**
**	This program is free software: you can redistribute it and/or modify
**	it under the terms of the GNU General Public License as published by
**	the Free Software Foundation, either version 3 of the License, or
**	(at your option) any later version.
**
**	This program is distributed in the hope that it will be useful,
**	but WITHOUT ANY WARRANTY; without even the implied warranty of
**	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
**	GNU General Public License for more details.
**
**	You should have received a copy of the GNU General Public License
**	along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

// The Win32 functions of windows.h (this folder), on top of SDL3 and the C library.

#include <windows.h>

#include <SDL3/SDL.h>
#include <dlfcn.h>
#include <glob.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <strings.h>
#include <sys/stat.h>
#include <unistd.h>

#include <string>

HMODULE LoadLibraryA(LPCSTR lpLibFileName)
{
	if (!lpLibFileName)
		return NULL;
	const char *name = lpLibFileName;
	if (strcasecmp(name, "d3d8.dll") == 0)
		name = "libdxvk_d3d8.so.0";
	return (HMODULE)dlopen(name, RTLD_NOW | RTLD_LOCAL);
}

FARPROC GetProcAddress(HMODULE hModule, LPCSTR lpProcName)
{
	if (!hModule || !lpProcName)
		return NULL;
	return (FARPROC)dlsym(hModule, lpProcName);
}

BOOL FreeLibrary(HMODULE hLibModule)
{
	return hLibModule && dlclose(hLibModule) == 0;
}

DWORD GetCurrentDirectoryA(DWORD nBufferLength, LPSTR lpBuffer)
{
	char path[4096];
	if (!getcwd(path, sizeof(path)))
		return 0;
	DWORD length = (DWORD)strlen(path);
	if (!lpBuffer || nBufferLength <= length)
		return length + 1;	// the size needed, with the terminating zero
	memcpy(lpBuffer, path, length + 1);
	return length;
}

DWORD GetFileAttributesA(LPCSTR lpFileName)
{
	struct stat info;
	if (!lpFileName)
		return INVALID_FILE_ATTRIBUTES;
	char path[4096];
	windows_path_to_unix(path, sizeof(path), lpFileName);
	if (stat(path, &info) != 0)
		return INVALID_FILE_ATTRIBUTES;
	DWORD attributes = S_ISDIR(info.st_mode) ? FILE_ATTRIBUTE_DIRECTORY : 0;
	if (access(path, W_OK) != 0)
		attributes |= FILE_ATTRIBUTE_READONLY;
	return attributes ? attributes : FILE_ATTRIBUTE_NORMAL;
}

BOOL SetCurrentDirectoryA(LPCSTR lpPathName)
{
	if (!lpPathName)
		return FALSE;
	char path[4096];
	windows_path_to_unix(path, sizeof(path), lpPathName);
	return chdir(path) == 0;
}

BOOL DeleteFileA(LPCSTR lpFileName)
{
	if (!lpFileName)
		return FALSE;
	char path[4096];
	windows_path_to_unix(path, sizeof(path), lpFileName);
	return unlink(path) == 0;
}

BOOL RemoveDirectoryA(LPCSTR lpPathName)
{
	if (!lpPathName)
		return FALSE;
	char path[4096];
	windows_path_to_unix(path, sizeof(path), lpPathName);
	return rmdir(path) == 0;
}

DWORD GetTempPathA(DWORD nBufferLength, LPSTR lpBuffer)
{
	const char *path = getenv("TMPDIR");
	if (!path || !*path)
		path = "/tmp";
	DWORD length = (DWORD)strlen(path) + 1;	// with the slash at the end
	if (!lpBuffer || nBufferLength <= length)
		return length + 1;
	snprintf(lpBuffer, nBufferLength, "%s/", path);
	return length;
}

UINT GetTempFileNameA(LPCSTR lpPathName, LPCSTR lpPrefixString, UINT uUnique, LPSTR lpTempFileName)
{
	if (!lpPathName || !lpTempFileName)
		return 0;
	const char *prefix = lpPrefixString ? lpPrefixString : "";
	const char *separator = (*lpPathName && lpPathName[strlen(lpPathName) - 1] != '/') ? "/" : "";
	if (uUnique != 0) {
		// The given number: the file isn't created.
		snprintf(lpTempFileName, MAX_PATH, "%s%s%.3s%X.tmp", lpPathName, separator, prefix, uUnique & 0xFFFF);
		return uUnique;
	}
	snprintf(lpTempFileName, MAX_PATH, "%s%s%.3sXXXXXX", lpPathName, separator, prefix);
	int file = mkstemp(lpTempFileName);
	if (file < 0)
		return 0;
	close(file);
	return 1;
}

// A search: the matches of the pattern, and the next one to return.
struct FindFileSearch
{
	glob_t Matches;
	size_t Next;
};

static BOOL Find_Next_Match(FindFileSearch *search, LPWIN32_FIND_DATAA data)
{
	while (search->Next < search->Matches.gl_pathc) {
		const char *path = search->Matches.gl_pathv[search->Next++];
		struct stat info;
		if (stat(path, &info) != 0)
			continue;
		memset(data, 0, sizeof(*data));
		data->dwFileAttributes = S_ISDIR(info.st_mode) ? FILE_ATTRIBUTE_DIRECTORY : FILE_ATTRIBUTE_NORMAL;
		data->nFileSizeHigh = (DWORD)((unsigned long long)info.st_size >> 32);
		data->nFileSizeLow = (DWORD)info.st_size;
		// Windows' time stamps: 100 ns since 1601.
		unsigned long long time = ((unsigned long long)info.st_mtime + 11644473600ULL) * 10000000ULL;
		data->ftLastWriteTime.dwLowDateTime = (DWORD)time;
		data->ftLastWriteTime.dwHighDateTime = (DWORD)(time >> 32);
		data->ftCreationTime = data->ftLastWriteTime;
		data->ftLastAccessTime = data->ftLastWriteTime;
		const char *name = strrchr(path, '/');
		name = name ? name + 1 : path;
		strncpy(data->cFileName, name, sizeof(data->cFileName) - 1);
		return TRUE;
	}
	return FALSE;
}

HANDLE FindFirstFileA(LPCSTR lpFileName, LPWIN32_FIND_DATAA lpFindFileData)
{
	if (!lpFileName || !lpFindFileData)
		return INVALID_HANDLE_VALUE;
	char pattern[4096];
	windows_path_to_unix(pattern, sizeof(pattern), lpFileName);
	FindFileSearch *search = new FindFileSearch;
	search->Next = 0;
	if (glob(pattern, 0, NULL, &search->Matches) != 0) {
		globfree(&search->Matches);
		delete search;
		return INVALID_HANDLE_VALUE;
	}
	if (!Find_Next_Match(search, lpFindFileData)) {
		globfree(&search->Matches);
		delete search;
		return INVALID_HANDLE_VALUE;
	}
	return (HANDLE)search;
}

BOOL FindNextFileA(HANDLE hFindFile, LPWIN32_FIND_DATAA lpFindFileData)
{
	if (!hFindFile || hFindFile == INVALID_HANDLE_VALUE || !lpFindFileData)
		return FALSE;
	return Find_Next_Match((FindFileSearch *)hFindFile, lpFindFileData);
}

BOOL FindClose(HANDLE hFindFile)
{
	if (!hFindFile || hFindFile == INVALID_HANDLE_VALUE)
		return FALSE;
	FindFileSearch *search = (FindFileSearch *)hFindFile;
	globfree(&search->Matches);
	delete search;
	return TRUE;
}

int MessageBoxA(HWND hWnd, LPCSTR lpText, LPCSTR lpCaption, UINT uType)
{
	SDL_MessageBoxFlags flags = SDL_MESSAGEBOX_INFORMATION;
	switch (uType & 0xF0) {
		case MB_ICONERROR: flags = SDL_MESSAGEBOX_ERROR; break;
		case MB_ICONWARNING: flags = SDL_MESSAGEBOX_WARNING; break;
	}

	SDL_MessageBoxButtonData buttons[3];
	int count = 0;
	switch (uType & 0x0F) {
		case MB_OKCANCEL:
			buttons[count++] = { SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT, IDOK, "OK" };
			buttons[count++] = { SDL_MESSAGEBOX_BUTTON_ESCAPEKEY_DEFAULT, IDCANCEL, "Cancel" };
			break;
		case MB_ABORTRETRYIGNORE:
			buttons[count++] = { 0, IDABORT, "Abort" };
			buttons[count++] = { 0, IDRETRY, "Retry" };
			buttons[count++] = { SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT | SDL_MESSAGEBOX_BUTTON_ESCAPEKEY_DEFAULT, IDIGNORE, "Ignore" };
			break;
		case MB_YESNO:
			buttons[count++] = { SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT, IDYES, "Yes" };
			buttons[count++] = { SDL_MESSAGEBOX_BUTTON_ESCAPEKEY_DEFAULT, IDNO, "No" };
			break;
		default:
			buttons[count++] = { SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT | SDL_MESSAGEBOX_BUTTON_ESCAPEKEY_DEFAULT, IDOK, "OK" };
			break;
	}

	SDL_MessageBoxData data = {};
	data.flags = flags;
	data.window = (SDL_Window *)hWnd;
	data.title = lpCaption ? lpCaption : "";
	data.message = lpText ? lpText : "";
	data.numbuttons = count;
	data.buttons = buttons;
	int button = buttons[0].buttonID;
	if (!SDL_ShowMessageBox(&data, &button)) {
		fprintf(stderr, "%s: %s\n", data.title, data.message);
		return (uType & 0x0F) == MB_ABORTRETRYIGNORE ? IDIGNORE : buttons[0].buttonID;
	}
	return button;
}

static std::string To_UTF8(const WideChar *text)
{
	const int size = text ? WideCharToMultiByte(CP_UTF8, 0, text, -1, NULL, 0, NULL, NULL) : 0;
	if (size <= 0)
		return std::string();
	std::string utf8(size, 0);
	WideCharToMultiByte(CP_UTF8, 0, text, -1, &utf8[0], size, NULL, NULL);
	utf8.resize(size - 1);
	return utf8;
}

int MessageBoxW(HWND hWnd, const WideChar *lpText, const WideChar *lpCaption, UINT uType)
{
	return MessageBoxA(hWnd, To_UTF8(lpText).c_str(), To_UTF8(lpCaption).c_str(), uType);
}

BOOL ShowWindow(HWND hWnd, int nCmdShow)
{
	if (!hWnd)
		return FALSE;
	return nCmdShow == SW_HIDE ? SDL_HideWindow((SDL_Window *)hWnd) : SDL_ShowWindow((SDL_Window *)hWnd);
}

BOOL IsIconic(HWND hWnd)
{
	return hWnd && (SDL_GetWindowFlags((SDL_Window *)hWnd) & SDL_WINDOW_MINIMIZED) != 0;
}

BOOL ClientToScreen(HWND hWnd, LPPOINT lpPoint)
{
	int x = 0, y = 0;
	if (!hWnd || !lpPoint || !SDL_GetWindowPosition((SDL_Window *)hWnd, &x, &y))
		return FALSE;
	lpPoint->x += x;
	lpPoint->y += y;
	return TRUE;
}

BOOL ScreenToClient(HWND hWnd, LPPOINT lpPoint)
{
	int x = 0, y = 0;
	if (!hWnd || !lpPoint || !SDL_GetWindowPosition((SDL_Window *)hWnd, &x, &y))
		return FALSE;
	lpPoint->x -= x;
	lpPoint->y -= y;
	return TRUE;
}

BOOL GetCursorPos(LPPOINT lpPoint)
{
	if (!lpPoint)
		return FALSE;
	float x = 0.0f, y = 0.0f;
	SDL_GetGlobalMouseState(&x, &y);
	lpPoint->x = (LONG)x;
	lpPoint->y = (LONG)y;
	return TRUE;
}

SHORT GetAsyncKeyState(int vKey)
{
	SDL_Scancode scancode;
	switch (vKey) {
		case VK_RETURN: scancode = SDL_SCANCODE_RETURN; break;
		case VK_INSERT: scancode = SDL_SCANCODE_INSERT; break;
		case VK_DELETE: scancode = SDL_SCANCODE_DELETE; break;
		case VK_F5: scancode = SDL_SCANCODE_F5; break;
		case VK_F6: scancode = SDL_SCANCODE_F6; break;
		case VK_F7: scancode = SDL_SCANCODE_F7; break;
		case VK_F8: scancode = SDL_SCANCODE_F8; break;
		default: return 0;
	}
	return SDL_GetKeyboardState(NULL)[scancode] ? (SHORT)0x8000 : 0;
}

BOOL SetWindowTextA(HWND hWnd, LPCSTR lpString)
{
	return hWnd && lpString && SDL_SetWindowTitle((SDL_Window *)hWnd, lpString);
}

BOOL SetWindowTextW(HWND hWnd, const WideChar *lpString)
{
	return SetWindowTextA(hWnd, To_UTF8(lpString).c_str());
}

HKL GetKeyboardLayout(DWORD idThread)
{
	const bool azerty = SDL_GetKeyFromScancode(SDL_SCANCODE_Q, SDL_KMOD_NONE, false) == SDLK_A;
	return (HKL)(uintptr_t)(azerty ? 0x040C : 0x0409);
}

BOOL GetClientRect(HWND hWnd, LPRECT lpRect)
{
	int width = 0, height = 0;
	if (!hWnd || !lpRect || !SDL_GetWindowSize((SDL_Window *)hWnd, &width, &height))
		return FALSE;
	lpRect->left = 0;
	lpRect->top = 0;
	lpRect->right = width;
	lpRect->bottom = height;
	return TRUE;
}

BOOL GetWindowRect(HWND hWnd, LPRECT lpRect)
{
	int x = 0, y = 0;
	if (!GetClientRect(hWnd, lpRect) || !SDL_GetWindowPosition((SDL_Window *)hWnd, &x, &y))
		return FALSE;
	lpRect->left += x;
	lpRect->top += y;
	lpRect->right += x;
	lpRect->bottom += y;
	return TRUE;
}

LONG GetWindowLong(HWND hWnd, int nIndex)
{
	return 0;
}

BOOL AdjustWindowRect(LPRECT lpRect, DWORD dwStyle, BOOL bMenu)
{
	return lpRect != NULL;
}

BOOL SetWindowPos(HWND hWnd, HWND hWndInsertAfter, int X, int Y, int cx, int cy, UINT uFlags)
{
	SDL_Window *window = (SDL_Window *)hWnd;
	if (!window)
		return FALSE;
	if (!(uFlags & SWP_NOZORDER)) {
		if (hWndInsertAfter == HWND_TOPMOST)
			SDL_SetWindowAlwaysOnTop(window, true);
		else if (hWndInsertAfter == HWND_NOTOPMOST)
			SDL_SetWindowAlwaysOnTop(window, false);
	}
	if (!(uFlags & SWP_NOSIZE))
		SDL_SetWindowSize(window, cx, cy);
	if (!(uFlags & SWP_NOMOVE))
		SDL_SetWindowPosition(window, X, Y);
	return TRUE;
}

HWND GetDesktopWindow(void)
{
	return NULL;
}

HDC GetDC(HWND hWnd)
{
	return NULL;
}

int ReleaseDC(HWND hWnd, HDC hDC)
{
	return 0;
}

BOOL SetDeviceGammaRamp(HDC hDC, LPVOID lpRamp)
{
	return FALSE;
}
