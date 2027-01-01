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

// <windows.h> for Direct3D 8 from DXVK on Unix (RTS_DXVK): DXVK Native's Windows types, and
// the Win32 functions that the renderer calls. The window is an SDL window (DXVK's SDL3
// window system integration), so HWND is an SDL_Window*.

#pragma once

#include_next <windows.h>

#include <pthread.h>
#include <stddef.h>

#include "unicode_compat.h"

#ifndef LOWORD
#define LOWORD(l) ((WORD)(((DWORD)(l)) & 0xffff))
#endif
#ifndef HIWORD
#define HIWORD(l) ((WORD)((((DWORD)(l)) >> 16) & 0xffff))
#endif
#ifndef MAKEWORD
#define MAKEWORD(a, b) ((WORD)(((BYTE)(a)) | (((WORD)((BYTE)(b))) << 8)))
#endif
#ifndef LOBYTE
#define LOBYTE(w) ((BYTE)((w) & 0xff))
#endif
#ifndef HIBYTE
#define HIBYTE(w) ((BYTE)(((w) >> 8) & 0xff))
#endif
#ifndef MAKELONG
#define MAKELONG(a, b) ((LONG)(((WORD)(a)) | (((DWORD)((WORD)(b))) << 16)))
#endif

typedef void (*FARPROC)(void);

// COM automation: the games only pass IDispatch pointers through (the embedded browser).
struct IDispatch;
typedef IDispatch *LPDISPATCH;

// Dynamic libraries (dlopen); the names of Windows DLLs that have Unix counterparts are
// translated, D3D8.DLL to DXVK's library.
HMODULE LoadLibraryA(LPCSTR lpLibFileName);
#define LoadLibrary LoadLibraryA
FARPROC GetProcAddress(HMODULE hModule, LPCSTR lpProcName);
BOOL FreeLibrary(HMODULE hLibModule);

// Files.
#define INVALID_FILE_ATTRIBUTES ((DWORD)-1)
#define FILE_ATTRIBUTE_READONLY 0x00000001
#define FILE_ATTRIBUTE_DIRECTORY 0x00000010
#define FILE_ATTRIBUTE_NORMAL 0x00000080
DWORD GetCurrentDirectoryA(DWORD nBufferLength, LPSTR lpBuffer);
#define GetCurrentDirectory GetCurrentDirectoryA
DWORD GetFileAttributesA(LPCSTR lpFileName);
#define GetFileAttributes GetFileAttributesA
BOOL SetCurrentDirectoryA(LPCSTR lpPathName);
#define SetCurrentDirectory SetCurrentDirectoryA
BOOL DeleteFileA(LPCSTR lpFileName);
#define DeleteFile DeleteFileA
DWORD GetTempPathA(DWORD nBufferLength, LPSTR lpBuffer);
#define GetTempPath GetTempPathA
UINT GetTempFileNameA(LPCSTR lpPathName, LPCSTR lpPrefixString, UINT uUnique, LPSTR lpTempFileName);
#define GetTempFileName GetTempFileNameA

// Searching for files: one wildcard pattern (glob) in a directory.
typedef struct _FILETIME {
	DWORD dwLowDateTime;
	DWORD dwHighDateTime;
} FILETIME, *LPFILETIME;

typedef struct _WIN32_FIND_DATAA {
	DWORD dwFileAttributes;
	FILETIME ftCreationTime;
	FILETIME ftLastAccessTime;
	FILETIME ftLastWriteTime;
	DWORD nFileSizeHigh;
	DWORD nFileSizeLow;
	DWORD dwReserved0;
	DWORD dwReserved1;
	CHAR cFileName[MAX_PATH];
	CHAR cAlternateFileName[14];
} WIN32_FIND_DATAA, *LPWIN32_FIND_DATAA;
typedef WIN32_FIND_DATAA WIN32_FIND_DATA;
typedef LPWIN32_FIND_DATAA LPWIN32_FIND_DATA;

HANDLE FindFirstFileA(LPCSTR lpFileName, LPWIN32_FIND_DATAA lpFindFileData);
#define FindFirstFile FindFirstFileA
BOOL FindNextFileA(HANDLE hFindFile, LPWIN32_FIND_DATAA lpFindFileData);
#define FindNextFile FindNextFileA
BOOL FindClose(HANDLE hFindFile);

// The header of a PE file (winnt.h).
typedef struct _IMAGE_FILE_HEADER {
	WORD Machine;
	WORD NumberOfSections;
	DWORD TimeDateStamp;
	DWORD PointerToSymbolTable;
	DWORD NumberOfSymbols;
	WORD SizeOfOptionalHeader;
	WORD Characteristics;
} IMAGE_FILE_HEADER, *PIMAGE_FILE_HEADER;

// Bitmap files (wingdi.h), as written to disk.
#pragma pack(push, 2)
typedef struct tagBITMAPFILEHEADER {
	WORD bfType;
	DWORD bfSize;
	WORD bfReserved1;
	WORD bfReserved2;
	DWORD bfOffBits;
} BITMAPFILEHEADER, *LPBITMAPFILEHEADER;
#pragma pack(pop)

typedef struct tagBITMAPINFOHEADER {
	DWORD biSize;
	LONG biWidth;
	LONG biHeight;
	WORD biPlanes;
	WORD biBitCount;
	DWORD biCompression;
	DWORD biSizeImage;
	LONG biXPelsPerMeter;
	LONG biYPelsPerMeter;
	DWORD biClrUsed;
	DWORD biClrImportant;
} BITMAPINFOHEADER, *LPBITMAPINFOHEADER;

#define BI_RGB 0L

// Message boxes (SDL message boxes).
#define MB_OK 0x00000000L
#define MB_OKCANCEL 0x00000001L
#define MB_ABORTRETRYIGNORE 0x00000002L
#define MB_YESNO 0x00000004L
#define MB_ICONERROR 0x00000010L
#define MB_ICONHAND MB_ICONERROR
#define MB_ICONSTOP MB_ICONERROR
#define MB_ICONQUESTION 0x00000020L
#define MB_ICONWARNING 0x00000030L
#define MB_ICONEXCLAMATION MB_ICONWARNING
#define MB_ICONINFORMATION 0x00000040L
#define MB_ICONASTERISK MB_ICONINFORMATION
#define MB_DEFBUTTON3 0x00000200L
#define MB_SYSTEMMODAL 0x00001000L
#define MB_TASKMODAL 0x00002000L
#define IDOK 1
#define IDCANCEL 2
#define IDABORT 3
#define IDRETRY 4
#define IDIGNORE 5
#define IDYES 6
#define IDNO 7
int MessageBoxA(HWND hWnd, LPCSTR lpText, LPCSTR lpCaption, UINT uType);
#define MessageBox MessageBoxA
int MessageBoxW(HWND hWnd, const WideChar *lpText, const WideChar *lpCaption, UINT uType);

// Windows.
#define GWL_STYLE (-16)
#define HWND_TOPMOST ((HWND)(intptr_t)-1)
#define HWND_NOTOPMOST ((HWND)(intptr_t)-2)
#define SWP_NOSIZE 0x0001
#define SWP_NOMOVE 0x0002
#define SWP_NOZORDER 0x0004

BOOL GetClientRect(HWND hWnd, LPRECT lpRect);
BOOL GetWindowRect(HWND hWnd, LPRECT lpRect);
LONG GetWindowLong(HWND hWnd, int nIndex);
// SDL windows are sized by their client area: the rectangle stays as it is.
BOOL AdjustWindowRect(LPRECT lpRect, DWORD dwStyle, BOOL bMenu);
BOOL SetWindowPos(HWND hWnd, HWND hWndInsertAfter, int X, int Y, int cx, int cy, UINT uFlags);
#define SW_HIDE 0
#define SW_SHOW 5
BOOL ShowWindow(HWND hWnd, int nCmdShow);
BOOL IsIconic(HWND hWnd);
// Screen coordinates are only as good as the desktop tells them: Wayland keeps the position of
// the windows to itself, there they are those of the client area.
BOOL ClientToScreen(HWND hWnd, LPPOINT lpPoint);
BOOL ScreenToClient(HWND hWnd, LPPOINT lpPoint);
BOOL GetCursorPos(LPPOINT lpPoint);
BOOL SetWindowTextA(HWND hWnd, LPCSTR lpString);
#define SetWindowText SetWindowTextA
BOOL SetWindowTextW(HWND hWnd, const WideChar *lpString);

// The desktop gamma ramp: SDL3 has none, so only Direct3D's own ramp (fullscreen) applies.
HWND GetDesktopWindow(void);
HDC GetDC(HWND hWnd);
int ReleaseDC(HWND hWnd, HDC hDC);
BOOL SetDeviceGammaRamp(HDC hDC, LPVOID lpRamp);

// What the game engine uses in addition (windows_system.cpp). Paths are Windows paths: '\\' or
// '/' between the folders, in any case.
#define FAR
#define CALLBACK
#define ERROR_SUCCESS 0L
#define ERROR_FILE_NOT_FOUND 2L
#define ERROR_OUTOFMEMORY 14L
#define ERROR_ALREADY_EXISTS 183L

// The path of a file on disk for a Windows path. The parts that don't exist stay as they are.
void windows_path_to_unix(char *path, size_t size, const char *windows_path);

BOOL CopyFileA(LPCSTR lpExistingFileName, LPCSTR lpNewFileName, BOOL bFailIfExists);
#define CopyFile CopyFileA
BOOL CreateDirectoryA(LPCSTR lpPathName, SECURITY_ATTRIBUTES *lpSecurityAttributes);
#define CreateDirectory CreateDirectoryA
BOOL RemoveDirectoryA(LPCSTR lpPathName);
#define RemoveDirectory RemoveDirectoryA
// The path of the program, as a Windows path (with backslashes).
DWORD GetModuleFileNameA(HMODULE hModule, LPSTR lpFilename, DWORD nSize);
#define GetModuleFileName GetModuleFileNameA

// The folders of the user (shlobj.h): the documents are in the home folder.
#define CSIDL_PERSONAL 0x0005
#define CSIDL_APPDATA 0x001a
#define CSIDL_DESKTOPDIRECTORY 0x0010
BOOL SHGetSpecialFolderPathA(HWND hwnd, LPSTR pszPath, int csidl, BOOL fCreate);
#define SHGetSpecialFolderPath SHGetSpecialFolderPathA
// The same in two steps: the item list is only the number of the folder.
typedef struct _ITEMIDLIST *LPITEMIDLIST;
inline HRESULT SHGetSpecialFolderLocation(HWND, int csidl, LPITEMIDLIST *ppidl)
{
	*ppidl = (LPITEMIDLIST)(intptr_t)csidl;
	return S_OK;
}
inline BOOL SHGetPathFromIDListA(LPITEMIDLIST pidl, LPSTR pszPath) { return SHGetSpecialFolderPathA(NULL, pszPath, (int)(intptr_t)pidl, FALSE); }
#define SHGetPathFromIDList SHGetPathFromIDListA

// The names of the user and the computer. *size: the size of the buffer, then the length.
#define UNLEN 256
#define MAX_COMPUTERNAME_LENGTH 63	// a host name; 15 on Windows
BOOL GetUserNameA(LPSTR lpBuffer, LPDWORD pcbBuffer);
#define GetUserName GetUserNameA
BOOL GetComputerNameA(LPSTR lpBuffer, LPDWORD nSize);
#define GetComputerName GetComputerNameA

// The registry does not exist: every function fails.
#define HKEY_CLASSES_ROOT ((HKEY)(uintptr_t)0x80000000)
#define HKEY_CURRENT_USER ((HKEY)(uintptr_t)0x80000001)
#define HKEY_LOCAL_MACHINE ((HKEY)(uintptr_t)0x80000002)
#define KEY_READ 0x20019
#define KEY_WRITE 0x20006
#define KEY_ALL_ACCESS 0xF003F
#define REG_SZ 1
#define REG_DWORD 4
#define REG_OPTION_NON_VOLATILE 0
typedef HKEY *PHKEY;
inline LONG RegOpenKeyEx(HKEY, LPCSTR, DWORD, DWORD, PHKEY) { return ERROR_FILE_NOT_FOUND; }
inline LONG RegCreateKey(HKEY, LPCSTR, PHKEY) { return ERROR_FILE_NOT_FOUND; }
inline LONG RegCreateKeyEx(HKEY, LPCSTR, DWORD, LPCSTR, DWORD, DWORD, SECURITY_ATTRIBUTES *, PHKEY, LPDWORD) { return ERROR_FILE_NOT_FOUND; }
inline LONG RegQueryValueEx(HKEY, LPCSTR, LPDWORD, LPDWORD, BYTE *, LPDWORD) { return ERROR_FILE_NOT_FOUND; }
inline LONG RegSetValueEx(HKEY, LPCSTR, DWORD, DWORD, const BYTE *, DWORD) { return ERROR_FILE_NOT_FOUND; }
inline LONG RegCloseKey(HKEY) { return ERROR_SUCCESS; }

// The date and the time. The formats: DATE_SHORTDATE or a picture of "yyyy", "MM" and "dd";
// the time without seconds.
typedef struct _SYSTEMTIME {
	WORD wYear;
	WORD wMonth;
	WORD wDayOfWeek;
	WORD wDay;
	WORD wHour;
	WORD wMinute;
	WORD wSecond;
	WORD wMilliseconds;
} SYSTEMTIME, *LPSYSTEMTIME;
void GetLocalTime(LPSYSTEMTIME lpSystemTime);

#define LOCALE_SYSTEM_DEFAULT 0x0800
#define DATE_SHORTDATE 0x00000001
#define TIME_NOSECONDS 0x00000002
#define TIME_NOTIMEMARKER 0x00000004
#define TIME_FORCE24HOURFORMAT 0x00000008
int GetDateFormatA(DWORD Locale, DWORD dwFlags, const SYSTEMTIME *lpDate, LPCSTR lpFormat, LPSTR lpDateStr, int cchDate);
#define GetDateFormat GetDateFormatA
int GetDateFormatW(DWORD Locale, DWORD dwFlags, const SYSTEMTIME *lpDate, const WideChar *lpFormat, WideChar *lpDateStr, int cchDate);
int GetTimeFormatA(DWORD Locale, DWORD dwFlags, const SYSTEMTIME *lpTime, LPCSTR lpFormat, LPSTR lpTimeStr, int cchTime);
#define GetTimeFormat GetTimeFormatA
int GetTimeFormatW(DWORD Locale, DWORD dwFlags, const SYSTEMTIME *lpTime, const WideChar *lpFormat, WideChar *lpTimeStr, int cchTime);

// The version of Windows: none of the Windows 9x family, which the game treats specially.
#define VER_PLATFORM_WIN32_WINDOWS 1
#define VER_PLATFORM_WIN32_NT 2
typedef struct _OSVERSIONINFOA {
	DWORD dwOSVersionInfoSize;
	DWORD dwMajorVersion;
	DWORD dwMinorVersion;
	DWORD dwBuildNumber;
	DWORD dwPlatformId;
	CHAR szCSDVersion[128];
} OSVERSIONINFO;
inline BOOL GetVersionEx(OSVERSIONINFO *info)
{
	info->dwMajorVersion = 5;
	info->dwMinorVersion = 1;
	info->dwBuildNumber = 2600;
	info->dwPlatformId = VER_PLATFORM_WIN32_NT;
	info->szCSDVersion[0] = 0;
	return TRUE;
}

// The text of an error of the last call (errno).
#define FORMAT_MESSAGE_FROM_SYSTEM 0x00001000
DWORD FormatMessageA(DWORD dwFlags, LPCVOID lpSource, DWORD dwMessageId, DWORD dwLanguageId, LPSTR lpBuffer, DWORD nSize, void *Arguments);
#define FormatMessage FormatMessageA
DWORD FormatMessageW(DWORD dwFlags, LPCVOID lpSource, DWORD dwMessageId, DWORD dwLanguageId, WideChar *lpBuffer, DWORD nSize, void *Arguments);

// Text conversions. The ANSI code page (CP_ACP) is Windows-1252's Latin-1 part.
#define CP_ACP 0
#define CP_UTF8 65001
int MultiByteToWideChar(UINT CodePage, DWORD dwFlags, LPCSTR lpMultiByteStr, int cbMultiByte, WideChar *lpWideCharStr, int cchWideChar);
int WideCharToMultiByte(UINT CodePage, DWORD dwFlags, const WideChar *lpWideCharStr, int cchWideChar, LPSTR lpMultiByteStr, int cbMultiByte, LPCSTR lpDefaultChar, BOOL *lpUsedDefaultChar);

// Memory. The Unix allocator has no handles, so only fixed blocks.
#define GMEM_FIXED 0x0000
#define GMEM_ZEROINIT 0x0040
LPVOID GlobalAlloc(UINT uFlags, SIZE_T dwBytes);
LPVOID GlobalFree(LPVOID hMem);
SIZE_T GlobalSize(LPVOID hMem);
struct MEMORYSTATUS_COMPAT {
	DWORD dwLength;
	DWORD dwMemoryLoad;
	SIZE_T dwTotalPhys;
	SIZE_T dwAvailPhys;
	SIZE_T dwTotalPageFile;
	SIZE_T dwAvailPageFile;
	SIZE_T dwTotalVirtual;
	SIZE_T dwAvailVirtual;
};
#define MEMORYSTATUS MEMORYSTATUS_COMPAT
void GlobalMemoryStatus(MEMORYSTATUS *lpBuffer);

// The high resolution clock: nanoseconds.
BOOL QueryPerformanceCounter(LARGE_INTEGER *lpPerformanceCount);
BOOL QueryPerformanceFrequency(LARGE_INTEGER *lpFrequency);

inline int MulDiv(int number, int numerator, int denominator)
{
	if (denominator == 0)
		return -1;
	const LONGLONG product = (LONGLONG)number * numerator, half = (denominator < 0 ? -(LONGLONG)denominator : denominator) / 2;
	return (int)((product + (product < 0 ? -half : half)) / denominator);
}

#define SEVERITY_SUCCESS 0
#define SEVERITY_ERROR 1
#define FACILITY_ITF 4

// Threads.
typedef DWORD (*LPTHREAD_START_ROUTINE)(LPVOID lpThreadParameter);
HANDLE CreateThread(SECURITY_ATTRIBUTES *lpThreadAttributes, SIZE_T dwStackSize, LPTHREAD_START_ROUTINE lpStartAddress, LPVOID lpParameter, DWORD dwCreationFlags, LPDWORD lpThreadId);

// Ends the thread at its next cancellation point (most calls that wait).
BOOL TerminateThread(HANDLE hThread, DWORD dwExitCode);
void ExitProcess(UINT uExitCode) __attribute__((noreturn));

typedef struct _CRITICAL_SECTION {
	pthread_mutex_t mutex;
} CRITICAL_SECTION;
void InitializeCriticalSection(CRITICAL_SECTION *lpCriticalSection);
inline void DeleteCriticalSection(CRITICAL_SECTION *cs) { pthread_mutex_destroy(&cs->mutex); }
inline void EnterCriticalSection(CRITICAL_SECTION *cs) { pthread_mutex_lock(&cs->mutex); }
inline void LeaveCriticalSection(CRITICAL_SECTION *cs) { pthread_mutex_unlock(&cs->mutex); }

inline LONG InterlockedIncrement(volatile LONG *value) { return __atomic_add_fetch(value, 1, __ATOMIC_SEQ_CST); }
inline LONG InterlockedDecrement(volatile LONG *value) { return __atomic_sub_fetch(value, 1, __ATOMIC_SEQ_CST); }

// Structured exceptions of Windows, which become C++ exceptions there: a crash is a signal here.
struct EXCEPTION_POINTERS;
#define _set_se_translator(function)

// The input settings of the desktop.
inline UINT GetDoubleClickTime(void) { return 500; }
#define VK_RETURN 0x0D
#define VK_INSERT 0x2D
#define VK_DELETE 0x2E
#define VK_F5 0x74
#define VK_F6 0x75
#define VK_F7 0x76
#define VK_F8 0x77
// Only the keys above; tells whether the key is down now, not whether it was pressed before.
SHORT GetAsyncKeyState(int vKey);

// The language of the keyboard, which the game asks for to find French keyboards: French if the
// letters are laid out as AZERTY, else US English.
typedef HANDLE HKL;
HKL GetKeyboardLayout(DWORD idThread);

// Fonts of the program itself (render2dsentence.cpp looks for the fonts with fontconfig).
// Returns how many were added.
int AddFontResourceA(LPCSTR lpszFilename);
#define AddFontResource AddFontResourceA
BOOL RemoveFontResourceA(LPCSTR lpFileName);
#define RemoveFontResource RemoveFontResourceA
int AddFontResourceExA(LPCSTR lpszFilename, DWORD fl, void *pdv);
#define AddFontResourceEx AddFontResourceExA
BOOL RemoveFontResourceExA(LPCSTR lpFileName, DWORD fl, void *pdv);
#define RemoveFontResourceEx RemoveFontResourceExA
