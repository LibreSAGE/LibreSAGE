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

// String functions of the Windows C runtime that Unix spells differently.

#ifndef STRING_COMPAT_H
#define STRING_COMPAT_H

#ifdef _UNIX

#include <stdio.h>
#include <stdarg.h>
#include <ctype.h>
#include <strings.h>
#include <wchar.h>

inline int stricmp(const char *a, const char *b) { return strcasecmp(a, b); }
inline int strnicmp(const char *a, const char *b, size_t n) { return strncasecmp(a, b, n); }
inline int _stricmp(const char *a, const char *b) { return strcasecmp(a, b); }
inline int _strnicmp(const char *a, const char *b, size_t n) { return strncasecmp(a, b, n); }
inline int _wcsicmp(const wchar_t *a, const wchar_t *b) { return wcscasecmp(a, b); }
inline int strcmpi(const char *a, const char *b) { return strcasecmp(a, b); }
inline char *_strlwr(char *s) { for (char *c = s; *c; ++c) *c = (char)tolower((unsigned char)*c); return s; }
inline char *_strupr(char *s) { for (char *c = s; *c; ++c) *c = (char)toupper((unsigned char)*c); return s; }
inline char *strlwr(char *s) { return _strlwr(s); }
inline char *strupr(char *s) { return _strupr(s); }
#define _snprintf snprintf
#define _vsnwprintf vswprintf
#define _vsnprintf vsnprintf

#endif

#endif // STRING_COMPAT_H
