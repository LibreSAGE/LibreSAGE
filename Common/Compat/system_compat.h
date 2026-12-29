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

// Windows system functions and values, for Unix: the truth values, the error code of the last
// call (errno), the ID of the calling thread, the debugger output (stderr) and the breakpoint
// (SIGTRAP).

#ifndef SYSTEM_COMPAT_H
#define SYSTEM_COMPAT_H

#ifdef _UNIX

#include <errno.h>
#include <limits.h>	// UINT_MAX, which <windows.h> brings along
#include <math.h>
#include <wchar.h>
#include <pthread.h>
#include <signal.h>
#include <stddef.h>
#include <stdio.h>

#ifndef TRUE
#define TRUE 1
#endif
#ifndef FALSE
#define FALSE 0
#endif

// The path limits of the Visual C++ runtime (stdlib.h).
#define _MAX_PATH 260
#define _MAX_DRIVE 3
#define _MAX_DIR 256
#define _MAX_FNAME 256
#define _MAX_EXT 256

// float.h of the Visual C++ runtime.
#define _isnan(x) isnan(x)
#define _finite(x) isfinite(x)

// The wide character of the Windows API (as in DXVK Native's windows.h).
typedef wchar_t WCHAR;

// The generic text characters of the Windows API (tchar.h), in the ANSI build.
typedef char TCHAR;
typedef char *LPTSTR;
typedef const char *LPCTSTR;

inline int GetLastError(void) { return errno; }

inline unsigned long GetCurrentThreadId(void) { return (unsigned long)(size_t)pthread_self(); }

inline void OutputDebugString(const char *text) { fputs(text, stderr); }

inline void DebugBreak(void) { raise(SIGTRAP); }

#endif

#endif // SYSTEM_COMPAT_H
