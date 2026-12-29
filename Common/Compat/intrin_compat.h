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

// Processor intrinsics of current Visual C++, for every compiler:
//   __rdtsc()             time stamp counter
//   __debugbreak()        break into the debugger
//   cpuid_available()     whether the processor has the CPUID instruction
//   cpuid_compat()        CPUID
//
// Visual C++ 6.0 lacks these intrinsics and gets them as inline assembly. Current Visual C++
// has them on x86 and x64, GCC and Clang get them from their own builtins and intrinsic
// headers. Processors without CPUID or a readable time stamp counter get replacements.

#ifndef INTRIN_COMPAT_H
#define INTRIN_COMPAT_H

#include "compiler_compat.h"
#include "stdint_compat.h"

#if defined(_MSC_VER) && _MSC_VER < 1300

#pragma warning(push)
#pragma warning(disable : 4035) // no return value: the result is in edx:eax

__forceinline uint64_t __rdtsc(void)
{
	__asm _emit 0x0F
	__asm _emit 0x31
}

#pragma warning(pop)

__forceinline void __debugbreak(void)
{
	__asm int 3
}

// The ID flag of EFLAGS can be changed only on processors with CPUID.
inline bool cpuid_available(void)
{
	unsigned available;
	__asm
	{
		pushfd
		pop eax
		mov ecx, eax
		xor eax, 0x00200000
		push eax
		popfd
		pushfd
		pop eax
		xor eax, ecx
		push ecx
		popfd
		shr eax, 21
		and eax, 1
		mov available, eax
	}
	return available != 0;
}

inline void cpuid_compat(unsigned regs[4], unsigned leaf)
{
	unsigned a, b, c, d;
	__asm
	{
		push ebx
		mov eax, [leaf]
		xor ebx, ebx
		xor ecx, ecx
		xor edx, edx
		cpuid
		mov [a], eax
		mov [b], ebx
		mov [c], ecx
		mov [d], edx
		pop ebx
	}
	regs[0] = a;
	regs[1] = b;
	regs[2] = c;
	regs[3] = d;
}

#elif defined(_MSC_VER)

#include <intrin.h>

#if defined(_M_IX86) || defined(_M_X64)

// Every processor that runs code of current compilers has CPUID.
inline bool cpuid_available(void)
{
	return true;
}

inline void cpuid_compat(unsigned regs[4], unsigned leaf)
{
	int r[4];
	__cpuidex(r, (int)leaf, 0);
	for (int i = 0; i < 4; ++i)
		regs[i] = (unsigned)r[i];
}

#else

#if defined(_M_ARM64)
// The virtual counter of the generic timer stands in for the time stamp counter.
inline uint64_t __rdtsc(void)
{
	return (uint64_t)_ReadStatusReg(ARM64_CNTVCT);
}
#endif

inline bool cpuid_available(void)
{
	return false;
}

inline void cpuid_compat(unsigned regs[4], unsigned)
{
	regs[0] = regs[1] = regs[2] = regs[3] = 0;
}

#endif

#elif defined(__GNUC__) // GCC and Clang

#if defined(__has_builtin)
#if __has_builtin(__builtin_debugtrap)
#define __debugbreak() __builtin_debugtrap()
#endif
#endif
#if !defined(__debugbreak)
#include <signal.h>
#define __debugbreak() raise(SIGTRAP)
#endif

#if defined(__i386__) || defined(__x86_64__)

// __rdtsc. <x86intrin.h> has it too, but takes GCC 0.2 seconds: it has all the vector instructions.
#if __has_include(<x86gprintrin.h>)
#include <x86gprintrin.h>
#else
#include <x86intrin.h>
#endif
#include <cpuid.h>

// __get_cpuid_max checks the ID flag of EFLAGS on 32-bit x86, and returns 0 without CPUID.
inline bool cpuid_available(void)
{
	return __get_cpuid_max(0, 0) != 0;
}

inline void cpuid_compat(unsigned regs[4], unsigned leaf)
{
	__cpuid_count(leaf, 0, regs[0], regs[1], regs[2], regs[3]);
}

#else

#include <chrono>

// No time stamp counter that user code may read everywhere (__builtin_readcyclecounter
// reads a register that the kernel may not allow): nanoseconds of a steady clock instead.
inline uint64_t __rdtsc(void)
{
	return (uint64_t)std::chrono::duration_cast<std::chrono::nanoseconds>(
		std::chrono::steady_clock::now().time_since_epoch()).count();
}

inline bool cpuid_available(void)
{
	return false;
}

inline void cpuid_compat(unsigned regs[4], unsigned)
{
	regs[0] = regs[1] = regs[2] = regs[3] = 0;
}

#endif

// The rotations of Visual C++ (<stdlib.h>), as functions that code may overload; on x86,
// the headers of the compiler have them as macros.
#undef _rotl
#undef _rotr
inline unsigned int _rotl(unsigned int value, int shift)
{
	shift &= 31;
	return shift ? (value << shift) | (value >> (32 - shift)) : value;
}
inline unsigned int _rotr(unsigned int value, int shift)
{
	shift &= 31;
	return shift ? (value >> shift) | (value << (32 - shift)) : value;
}

#else

#error intrin_compat.h: unknown compiler

#endif

#endif // INTRIN_COMPAT_H
