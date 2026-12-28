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

// Keywords of Visual C++ that GCC and Clang spell differently.

#ifndef COMPILER_COMPAT_H
#define COMPILER_COMPAT_H

#if !defined(_MSC_VER)

#ifndef __forceinline
#define __forceinline inline __attribute__((always_inline))
#endif

// Calling conventions: on x86, GCC and Clang know the attributes; elsewhere there is only
// one convention.
#if defined(__i386__)
#define __cdecl __attribute__((cdecl))
#define __stdcall __attribute__((stdcall))
#else
#define __cdecl
#define __stdcall
#endif
#define _cdecl __cdecl
#define _stdcall __stdcall

// stdlib.h of Visual C++
#define __min(a, b) (((a) < (b)) ? (a) : (b))
#define __max(a, b) (((a) > (b)) ? (a) : (b))

#endif

// The underlying type of an enum that is declared before its definition (enum X ENUM_INT;),
// at both places. Standard C++ needs it for the declaration. Visual C++ 6.0 does not know the
// syntax; its enums are ints anyway.
#if defined(_MSC_VER) && _MSC_VER < 1300
#define ENUM_INT
#else
#define ENUM_INT : int
#endif

#endif // COMPILER_COMPAT_H
