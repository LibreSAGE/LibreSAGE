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

// String functions of the Windows C runtime that Unix spells differently.

#ifndef STRING_COMPAT_H
#define STRING_COMPAT_H

#ifdef _UNIX

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <ctype.h>
#include <strings.h>

inline int stricmp(const char *a, const char *b) { return strcasecmp(a, b); }
inline int strnicmp(const char *a, const char *b, size_t n) { return strncasecmp(a, b, n); }
inline int _stricmp(const char *a, const char *b) { return strcasecmp(a, b); }
inline int _strnicmp(const char *a, const char *b, size_t n) { return strncasecmp(a, b, n); }
inline int strcmpi(const char *a, const char *b) { return strcasecmp(a, b); }
extern "C" {	// the GameSpy SDK declares these two as well
inline char *_strlwr(char *s) { for (char *c = s; *c; ++c) *c = (char)tolower((unsigned char)*c); return s; }
inline char *_strupr(char *s) { for (char *c = s; *c; ++c) *c = (char)toupper((unsigned char)*c); return s; }
}
inline char *strlwr(char *s) { return _strlwr(s); }
inline char *strupr(char *s) { return _strupr(s); }
inline char *_strdup(const char *s) { return strdup(s); }

// The string functions of the Windows API (ANSI).
inline char *lstrcpy(char *dst, const char *src) { return strcpy(dst, src); }
inline char *lstrcpyn(char *dst, const char *src, int n)
{
	if (n <= 0) return dst;
	strncpy(dst, src, n - 1);
	dst[n - 1] = 0;
	return dst;
}
inline char *lstrcat(char *dst, const char *src) { return strcat(dst, src); }
inline int lstrlen(const char *s) { return s ? (int)strlen(s) : 0; }
inline int lstrcmp(const char *a, const char *b) { return strcmp(a, b); }
inline int lstrcmpi(const char *a, const char *b) { return strcasecmp(a, b); }

// Splits a path (with slashes or backslashes) into its directory, name and extension
// (stdlib.h of the Visual C++ runtime). Unix paths have no drive: it is always empty.
inline void _splitpath(const char *path, char *drive, char *dir, char *fname, char *ext)
{
	const char *name = path;
	for (const char *c = path; *c; ++c)
		if (*c == '/' || *c == '\\')
			name = c + 1;
	const char *dot = strrchr(name, '.');
	if (!dot)
		dot = name + strlen(name);
	if (drive)
		drive[0] = 0;
	if (dir) {
		memcpy(dir, path, name - path);
		dir[name - path] = 0;
	}
	if (fname) {
		memcpy(fname, name, dot - name);
		fname[dot - name] = 0;
	}
	if (ext)
		strcpy(ext, dot);
}

// Numbers as text (stdlib.h of the Visual C++ runtime): bases 10 (signed) and 16.
inline char *_itoa(int value, char *buffer, int base)
{
	sprintf(buffer, base == 16 ? "%x" : "%d", value);
	return buffer;
}
inline char *itoa(int value, char *buffer, int base) { return _itoa(value, buffer, base); }

#define _snprintf snprintf

#endif

// The wide strings, and _vsnprintf.
#include "unicode_compat.h"

#endif // STRING_COMPAT_H
