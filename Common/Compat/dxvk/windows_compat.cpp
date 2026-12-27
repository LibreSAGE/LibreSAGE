/*
**	Command & Conquer Generals Zero Hour(tm)
**	Copyright 2025 Electronic Arts Inc.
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
	if (!lpFileName || stat(lpFileName, &info) != 0)
		return INVALID_FILE_ATTRIBUTES;
	DWORD attributes = S_ISDIR(info.st_mode) ? FILE_ATTRIBUTE_DIRECTORY : 0;
	if (access(lpFileName, W_OK) != 0)
		attributes |= FILE_ATTRIBUTE_READONLY;
	return attributes ? attributes : FILE_ATTRIBUTE_NORMAL;
}

// Windows paths to Unix paths: backslashes become slashes.
static void To_Unix_Path(char *path, size_t size, const char *windows_path)
{
	size_t i = 0;
	for (; windows_path[i] && i + 1 < size; ++i)
		path[i] = windows_path[i] == '\\' ? '/' : windows_path[i];
	path[i] = '\0';
}

BOOL SetCurrentDirectoryA(LPCSTR lpPathName)
{
	if (!lpPathName)
		return FALSE;
	char path[4096];
	To_Unix_Path(path, sizeof(path), lpPathName);
	return chdir(path) == 0;
}

BOOL DeleteFileA(LPCSTR lpFileName)
{
	if (!lpFileName)
		return FALSE;
	char path[4096];
	To_Unix_Path(path, sizeof(path), lpFileName);
	return unlink(path) == 0;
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
	To_Unix_Path(pattern, sizeof(pattern), lpFileName);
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

	SDL_MessageBoxButtonData buttons[2];
	int count = 0;
	switch (uType & 0x0F) {
		case MB_OKCANCEL:
			buttons[count++] = { SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT, IDOK, "OK" };
			buttons[count++] = { SDL_MESSAGEBOX_BUTTON_ESCAPEKEY_DEFAULT, IDCANCEL, "Cancel" };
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
		return buttons[0].buttonID;
	}
	return button;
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
