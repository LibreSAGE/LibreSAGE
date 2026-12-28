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

// <io.h>, <direct.h> and the file functions of <stdio.h> of the Visual C++ runtime, for Unix.
// The game names files as on Windows ('\' between the folders, in any case), so the functions
// that take a path translate it (windows_path_to_unix() of dxvk/windows.h).

#ifndef IO_COMPAT_H
#define IO_COMPAT_H

#include <windows.h>
#include <errno.h>
#include <fcntl.h>
#include <cstdio>	// before our macros: it undefines fopen
#include <sys/stat.h>
#include <unistd.h>

#define _O_RDONLY O_RDONLY
#define _O_WRONLY O_WRONLY
#define _O_RDWR O_RDWR
#define _O_CREAT O_CREAT
#define _O_TRUNC O_TRUNC
#define _O_APPEND O_APPEND
// Text and binary files are the same.
#define _O_TEXT 0
#define _O_BINARY 0
#define _S_IREAD (S_IRUSR | S_IRGRP | S_IROTH)
#define _S_IWRITE S_IWUSR
#define _S_IFDIR S_IFDIR

struct windows_path
{
	char path[4096];
	windows_path(const char *name) { windows_path_to_unix(path, sizeof(path), name); }
	operator const char *() const { return path; }
};

inline FILE *windows_fopen(const char *name, const char *mode) { return fopen(windows_path(name), mode); }
#define fopen windows_fopen
inline int windows_remove(const char *name) { return ::remove(windows_path(name)); }
inline int windows_rename(const char *from, const char *to) { return ::rename(windows_path(from), windows_path(to)); }

inline int _open(const char *name, int flags, int mode = 0) { return ::open(windows_path(name), flags, mode); }
inline int _close(int handle) { return ::close(handle); }
inline int _read(int handle, void *buffer, unsigned int count) { return (int)::read(handle, buffer, count); }
inline int _write(int handle, const void *buffer, unsigned int count) { return (int)::write(handle, buffer, count); }
inline long _lseek(int handle, long offset, int origin) { return (long)::lseek(handle, offset, origin); }
inline int _access(const char *name, int mode) { return ::access(windows_path(name), mode); }
inline int _chmod(const char *name, int mode) { return ::chmod(windows_path(name), mode); }
inline char *_getcwd(char *buffer, int size) { return ::getcwd(buffer, size); }
inline int _unlink(const char *name) { return ::unlink(windows_path(name)); }
inline int _mkdir(const char *name) { return ::mkdir(windows_path(name), 0777); }
struct _stat : stat {};
inline int _stat(const char *name, struct _stat *info) { return ::stat(windows_path(name), info); }

#endif // IO_COMPAT_H
