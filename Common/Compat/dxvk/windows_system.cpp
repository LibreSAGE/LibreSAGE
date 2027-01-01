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

// The Win32 functions of windows.h (this folder) that the game engine uses besides those of the
// renderer: paths, the user, the date, text, memory and threads.

#include <windows.h>

#include <SDL3/SDL_filesystem.h>
#include <dirent.h>
#ifdef RTS_FONTCONFIG
#include <fontconfig/fontconfig.h>
#endif
#include <errno.h>
#include <limits.h>
#include <malloc.h>
#include <pwd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <sys/stat.h>
#include <sys/sysinfo.h>
#include <time.h>
#include <unistd.h>
#include <unicode/ucal.h>
#include <unicode/udat.h>

#include <string>

// The name of an entry of a folder, ignoring case; empty if there is none.
static std::string Find_Entry(const std::string &folder, const std::string &name)
{
	std::string found;
	DIR *dir = opendir(folder.empty() ? "." : folder.c_str());
	if (!dir)
		return found;
	while (dirent *entry = readdir(dir)) {
		if (strcasecmp(entry->d_name, name.c_str()) == 0) {
			found = entry->d_name;
			break;
		}
	}
	closedir(dir);
	return found;
}

void windows_path_to_unix(char *path, size_t size, const char *windows_path)
{
	const int last_error = errno;
	std::string name(windows_path);
	for (size_t i = 0; i < name.size(); ++i)
		if (name[i] == '\\')
			name[i] = '/';

	struct stat info;
	if (!name.empty() && stat(name.c_str(), &info) != 0) {
		// Look for each part in its folder.
		std::string resolved;
		size_t start = 0;
		while (start < name.size()) {
			size_t end = name.find('/', start);
			if (end == std::string::npos)
				end = name.size();
			if (end > start) {
				std::string part = name.substr(start, end - start);
				if (stat((resolved + part).c_str(), &info) != 0) {
					std::string found = Find_Entry(resolved, part);
					if (!found.empty())
						part = found;
				}
				resolved += part;
			}
			if (end < name.size())
				resolved += '/';
			start = end + 1;
		}
		name = resolved;
	}
	snprintf(path, size, "%s", name.c_str());
	errno = last_error;
}

BOOL CopyFileA(LPCSTR lpExistingFileName, LPCSTR lpNewFileName, BOOL bFailIfExists)
{
	if (!lpExistingFileName || !lpNewFileName)
		return FALSE;
	char from[4096], to[4096];
	windows_path_to_unix(from, sizeof(from), lpExistingFileName);
	windows_path_to_unix(to, sizeof(to), lpNewFileName);

	FILE *in = fopen(from, "rb");
	if (!in)
		return FALSE;
	FILE *out = fopen(to, bFailIfExists ? "wbx" : "wb");
	if (!out) {
		const int error = errno;
		fclose(in);
		errno = error;
		return FALSE;
	}
	char buffer[65536];
	size_t count;
	bool ok = true;
	while (ok && (count = fread(buffer, 1, sizeof(buffer), in)) > 0)
		ok = fwrite(buffer, 1, count, out) == count;
	ok = ok && !ferror(in);
	fclose(in);
	return (fclose(out) == 0) && ok;
}

BOOL CreateDirectoryA(LPCSTR lpPathName, SECURITY_ATTRIBUTES *lpSecurityAttributes)
{
	if (!lpPathName)
		return FALSE;
	char path[4096];
	windows_path_to_unix(path, sizeof(path), lpPathName);
	return mkdir(path, 0777) == 0;
}

DWORD GetModuleFileNameA(HMODULE hModule, LPSTR lpFilename, DWORD nSize)
{
	if (!lpFilename || nSize == 0)
		return 0;
	char path[PATH_MAX];
	ssize_t length = readlink("/proc/self/exe", path, sizeof(path) - 1);
	if (length < 0)
		length = 0;
	path[length] = 0;
	for (char *c = path; *c; ++c)
		if (*c == '/')
			*c = '\\';
	snprintf(lpFilename, nSize, "%s", path);
	return (DWORD)strlen(lpFilename);
}

BOOL SHGetSpecialFolderPathA(HWND hwnd, LPSTR pszPath, int csidl, BOOL fCreate)
{
	const char *path = SDL_GetUserFolder(csidl == CSIDL_DESKTOPDIRECTORY ? SDL_FOLDER_DESKTOP : SDL_FOLDER_HOME);
	if (!path || strlen(path) >= MAX_PATH)
		return FALSE;
	strcpy(pszPath, path);
	size_t length = strlen(pszPath);
	if (length > 1 && pszPath[length - 1] == '/')
		pszPath[length - 1] = 0;	// as on Windows
	return TRUE;
}

static BOOL Return_Name(const char *name, LPSTR buffer, LPDWORD size, DWORD terminator)
{
	if (!name || !buffer || !size || *size == 0)
		return FALSE;
	snprintf(buffer, *size, "%s", name);
	*size = (DWORD)strlen(buffer) + terminator;
	return TRUE;
}

BOOL GetUserNameA(LPSTR lpBuffer, LPDWORD pcbBuffer)
{
	const passwd *user = getpwuid(getuid());
	return Return_Name(user ? user->pw_name : getenv("USER"), lpBuffer, pcbBuffer, 1);
}

BOOL GetComputerNameA(LPSTR lpBuffer, LPDWORD nSize)
{
	char name[256];
	if (gethostname(name, sizeof(name)) != 0)
		return FALSE;
	name[sizeof(name) - 1] = 0;
	return Return_Name(name, lpBuffer, nSize, 0);
}

void GetLocalTime(LPSYSTEMTIME lpSystemTime)
{
	timespec now;
	clock_gettime(CLOCK_REALTIME, &now);
	tm local;
	localtime_r(&now.tv_sec, &local);
	lpSystemTime->wYear = (WORD)(local.tm_year + 1900);
	lpSystemTime->wMonth = (WORD)(local.tm_mon + 1);
	lpSystemTime->wDayOfWeek = (WORD)local.tm_wday;
	lpSystemTime->wDay = (WORD)local.tm_mday;
	lpSystemTime->wHour = (WORD)local.tm_hour;
	lpSystemTime->wMinute = (WORD)local.tm_min;
	lpSystemTime->wSecond = (WORD)local.tm_sec;
	lpSystemTime->wMilliseconds = (WORD)(now.tv_nsec / 1000000);
}

// A time (NULL: now) with a pattern of ICU, or as the short date of the locale.
static std::basic_string<UChar> Format_Time(const SYSTEMTIME *time, const UChar *pattern)
{
	SYSTEMTIME now;
	if (!time) {
		GetLocalTime(&now);
		time = &now;
	}

	std::basic_string<UChar> text;
	UErrorCode error = U_ZERO_ERROR;
	UCalendar *calendar = ucal_open(NULL, 0, NULL, UCAL_GREGORIAN, &error);
	ucal_setDateTime(calendar, time->wYear, time->wMonth - 1, time->wDay, time->wHour, time->wMinute, time->wSecond, &error);
	const UDate date = ucal_getMillis(calendar, &error);
	const UDateFormatStyle style = pattern ? UDAT_PATTERN : UDAT_SHORT;
	UDateFormat *format = udat_open(pattern ? UDAT_PATTERN : UDAT_NONE, style, NULL, NULL, 0, pattern, -1, &error);
	UChar buffer[256];
	const int32_t length = udat_format(format, date, buffer, 256, NULL, &error);
	if (U_SUCCESS(error) && length < 256)
		text.assign(buffer, length);
	udat_close(format);
	ucal_close(calendar);
	return text;
}

static int Return_Text(const std::basic_string<UChar> &text, WideChar *buffer, int size)
{
	const int length = (int)text.size() + 1;
	if (length > size)
		return 0;
	memcpy(buffer, text.c_str(), length * sizeof(WideChar));
	return length;
}

static int Return_Text(const std::basic_string<UChar> &text, char *buffer, int size)
{
	return WideCharToMultiByte(CP_ACP, 0, text.c_str(), -1, buffer, size, NULL, NULL);
}

// The pictures of Windows that the game uses (yyyy, MM, dd) mean the same in ICU.
int GetDateFormatA(DWORD Locale, DWORD dwFlags, const SYSTEMTIME *lpDate, LPCSTR lpFormat, LPSTR lpDateStr, int cchDate)
{
	std::basic_string<UChar> pattern;
	if (lpFormat)
		pattern = ansi_to_uchar(lpFormat, strlen(lpFormat));
	return Return_Text(Format_Time(lpDate, lpFormat ? pattern.c_str() : NULL), lpDateStr, cchDate);
}

int GetDateFormatW(DWORD Locale, DWORD dwFlags, const SYSTEMTIME *lpDate, const WideChar *lpFormat, WideChar *lpDateStr, int cchDate)
{
	return Return_Text(Format_Time(lpDate, lpFormat), lpDateStr, cchDate);
}

// The game asks for 24 hours, without seconds.
int GetTimeFormatA(DWORD Locale, DWORD dwFlags, const SYSTEMTIME *lpTime, LPCSTR lpFormat, LPSTR lpTimeStr, int cchTime)
{
	return Return_Text(Format_Time(lpTime, WIDE_TEXT("HH:mm")), lpTimeStr, cchTime);
}

int GetTimeFormatW(DWORD Locale, DWORD dwFlags, const SYSTEMTIME *lpTime, const WideChar *lpFormat, WideChar *lpTimeStr, int cchTime)
{
	return Return_Text(Format_Time(lpTime, WIDE_TEXT("HH:mm")), lpTimeStr, cchTime);
}

DWORD FormatMessageA(DWORD dwFlags, LPCVOID lpSource, DWORD dwMessageId, DWORD dwLanguageId, LPSTR lpBuffer, DWORD nSize, void *Arguments)
{
	if (!lpBuffer || nSize == 0)
		return 0;
	snprintf(lpBuffer, nSize, "%s", strerror((int)dwMessageId));
	return (DWORD)strlen(lpBuffer);
}

DWORD FormatMessageW(DWORD dwFlags, LPCVOID lpSource, DWORD dwMessageId, DWORD dwLanguageId, WideChar *lpBuffer, DWORD nSize, void *Arguments)
{
	char text[256];
	if (!lpBuffer || nSize == 0)
		return 0;
	FormatMessageA(dwFlags, lpSource, dwMessageId, dwLanguageId, text, sizeof(text), Arguments);
	int length = MultiByteToWideChar(CP_UTF8, 0, text, -1, lpBuffer, (int)nSize);
	return length > 0 ? (DWORD)length - 1 : 0;
}

int MultiByteToWideChar(UINT CodePage, DWORD dwFlags, LPCSTR lpMultiByteStr, int cbMultiByte, WideChar *lpWideCharStr, int cchWideChar)
{
	const size_t size = cbMultiByte < 0 ? strlen(lpMultiByteStr) + 1 : (size_t)cbMultiByte;
	std::basic_string<UChar> text;
	if (CodePage == CP_UTF8) {
		// never more units than bytes
		text.resize(size);
		int32_t length = 0;
		UErrorCode error = U_ZERO_ERROR;
		u_strFromUTF8WithSub(&text[0], (int32_t)size, &length, lpMultiByteStr, (int32_t)size, 0xFFFD, NULL, &error);
		text.resize(U_SUCCESS(error) ? (size_t)length : 0);
	} else {
		text = ansi_to_uchar(lpMultiByteStr, size);
	}
	if (cchWideChar == 0)
		return (int)text.size();
	if (text.size() > (size_t)cchWideChar)
		return 0;
	memcpy(lpWideCharStr, text.data(), text.size() * sizeof(WideChar));
	return (int)text.size();
}

int WideCharToMultiByte(UINT CodePage, DWORD dwFlags, const WideChar *lpWideCharStr, int cchWideChar, LPSTR lpMultiByteStr, int cbMultiByte, LPCSTR lpDefaultChar, BOOL *lpUsedDefaultChar)
{
	const size_t size = cchWideChar < 0 ? wcslen(lpWideCharStr) + 1 : (size_t)cchWideChar;
	std::string text;
	bool unmapped = false;
	if (CodePage == CP_UTF8) {
		// never more than three bytes for a unit
		text.resize(size * 3);
		int32_t length = 0;
		UErrorCode error = U_ZERO_ERROR;
		u_strToUTF8WithSub(&text[0], (int32_t)text.size(), &length, lpWideCharStr, (int32_t)size, 0xFFFD, NULL, &error);
		text.resize(U_SUCCESS(error) ? (size_t)length : 0);
	} else {
		text = uchar_to_ansi(lpWideCharStr, size, &unmapped);
	}
	if (lpUsedDefaultChar)
		*lpUsedDefaultChar = unmapped;
	if (cbMultiByte == 0)
		return (int)text.size();
	if (text.size() > (size_t)cbMultiByte)
		return 0;
	memcpy(lpMultiByteStr, text.data(), text.size());
	return (int)text.size();
}

LPVOID GlobalAlloc(UINT uFlags, SIZE_T dwBytes)
{
	return (uFlags & GMEM_ZEROINIT) ? calloc(1, dwBytes ? dwBytes : 1) : malloc(dwBytes);
}

LPVOID GlobalFree(LPVOID hMem)
{
	free(hMem);
	return NULL;
}

SIZE_T GlobalSize(LPVOID hMem)
{
	return malloc_usable_size(hMem);
}

void GlobalMemoryStatus(MEMORYSTATUS *lpBuffer)
{
	memset(lpBuffer, 0, sizeof(*lpBuffer));
	lpBuffer->dwLength = sizeof(*lpBuffer);
	struct sysinfo info;
	if (sysinfo(&info) != 0)
		return;
	lpBuffer->dwTotalPhys = (SIZE_T)info.totalram * info.mem_unit;
	lpBuffer->dwAvailPhys = (SIZE_T)(info.freeram + info.bufferram) * info.mem_unit;
	lpBuffer->dwTotalPageFile = lpBuffer->dwTotalPhys + (SIZE_T)info.totalswap * info.mem_unit;
	lpBuffer->dwAvailPageFile = lpBuffer->dwAvailPhys + (SIZE_T)info.freeswap * info.mem_unit;
	lpBuffer->dwTotalVirtual = lpBuffer->dwTotalPageFile;
	lpBuffer->dwAvailVirtual = lpBuffer->dwAvailPageFile;
	lpBuffer->dwMemoryLoad = (DWORD)(100 - lpBuffer->dwAvailPhys * 100 / (lpBuffer->dwTotalPhys + 1));
}

BOOL QueryPerformanceCounter(LARGE_INTEGER *lpPerformanceCount)
{
	timespec now;
	clock_gettime(CLOCK_MONOTONIC, &now);
	lpPerformanceCount->QuadPart = (LONGLONG)now.tv_sec * 1000000000LL + now.tv_nsec;
	return TRUE;
}

BOOL QueryPerformanceFrequency(LARGE_INTEGER *lpFrequency)
{
	lpFrequency->QuadPart = 1000000000LL;
	return TRUE;
}

struct ThreadStart
{
	LPTHREAD_START_ROUTINE Function;
	LPVOID Parameter;
};

static void *Run_Thread(void *data)
{
	ThreadStart start = *(ThreadStart *)data;
	delete (ThreadStart *)data;
	start.Function(start.Parameter);
	return NULL;
}

// The thread runs on its own: the handle only tells that it was started.
HANDLE CreateThread(SECURITY_ATTRIBUTES *lpThreadAttributes, SIZE_T dwStackSize, LPTHREAD_START_ROUTINE lpStartAddress, LPVOID lpParameter, DWORD dwCreationFlags, LPDWORD lpThreadId)
{
	ThreadStart *start = new ThreadStart;
	start->Function = lpStartAddress;
	start->Parameter = lpParameter;
	pthread_t thread;
	if (pthread_create(&thread, NULL, Run_Thread, start) != 0) {
		delete start;
		return NULL;
	}
	pthread_detach(thread);
	if (lpThreadId)
		*lpThreadId = (DWORD)(uintptr_t)thread;
	return (HANDLE)(uintptr_t)thread;
}

BOOL TerminateThread(HANDLE hThread, DWORD dwExitCode)
{
	return hThread && pthread_cancel((pthread_t)(uintptr_t)hThread) == 0;
}

void ExitProcess(UINT uExitCode)
{
	fflush(NULL);
	_exit((int)uExitCode);
}

int AddFontResourceA(LPCSTR lpszFilename)
{
	if (!lpszFilename)
		return 0;
	char path[4096];
	windows_path_to_unix(path, sizeof(path), lpszFilename);
#ifdef RTS_FONTCONFIG
	return access(path, R_OK) == 0 && FcConfigAppFontAddFile(NULL, (const FcChar8 *)path) ? 1 : 0;
#else
	return 0;
#endif
}

BOOL RemoveFontResourceA(LPCSTR lpFileName)
{
	return TRUE;	// fontconfig keeps them until the program ends
}

// The fonts that fontconfig loads are private in any case.
int AddFontResourceExA(LPCSTR lpszFilename, DWORD, void *)
{
	return AddFontResourceA(lpszFilename);
}

BOOL RemoveFontResourceExA(LPCSTR lpFileName, DWORD, void *)
{
	return RemoveFontResourceA(lpFileName);
}

void InitializeCriticalSection(CRITICAL_SECTION *lpCriticalSection)
{
	// The same thread may enter it again.
	pthread_mutexattr_t attributes;
	pthread_mutexattr_init(&attributes);
	pthread_mutexattr_settype(&attributes, PTHREAD_MUTEX_RECURSIVE);
	pthread_mutex_init(&lpCriticalSection->mutex, &attributes);
	pthread_mutexattr_destroy(&attributes);
}
