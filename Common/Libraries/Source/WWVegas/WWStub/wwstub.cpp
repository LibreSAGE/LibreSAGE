/*
**	Command & Conquer Generals(tm)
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

// wwstub.cpp: what the game engine provides to WWLib, for programs that link the
// WW libraries without the engine (wdump, W3DView):
// - the global operator new and delete and the W3D memory pools that WWLib's always.h
//   declares (the game's GameMemory.cpp), on the C runtime's heap;
// - in Debug and Internal builds, the debug log and crash functions of Common/Debug.h,
//   which WWDebug uses (the game's Debug.cpp).

#include "always.h"
#include "Common/Debug.h"
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#ifdef _WINDOWS
#include <windows.h>
#endif

#ifdef RTS_ASAN
// AddressSanitizer has its own, which find memory that is freed in another way than allocated.
void * __cdecl operator new(size_t size, const char *, int) { return ::operator new(size); }
void __cdecl operator delete(void *p, const char *, int) { ::operator delete(p); }
void * __cdecl operator new[](size_t size, const char *, int) { return ::operator new[](size); }
void __cdecl operator delete[](void *p, const char *, int) { ::operator delete[](p); }
#else
void * __cdecl operator new(size_t size)
{
	return malloc(size != 0 ? size : 1);
}

void __cdecl operator delete(void *p)
{
	free(p);
}

void * __cdecl operator new[](size_t size)
{
	return malloc(size != 0 ? size : 1);
}

void __cdecl operator delete[](void *p)
{
	free(p);
}

// The debug versions (MSGW3DNEW, W3DNEW in Debug and Internal builds).
void * __cdecl operator new(size_t size, const char *, int)
{
	return malloc(size != 0 ? size : 1);
}

void __cdecl operator delete(void *p, const char *, int)
{
	free(p);
}

void * __cdecl operator new[](size_t size, const char *, int)
{
	return malloc(size != 0 ? size : 1);
}

void __cdecl operator delete[](void *p, const char *, int)
{
	free(p);
}

#endif // RTS_ASAN

// The memory pools of the W3D classes (W3DMPO_GLUE in always.h). The game's are
// GameMemory.cpp's pools; here every block comes from the C runtime's heap, and a pool is
// only its name.
void* createW3DMemPool(const char *poolName, int /*allocationSize*/)
{
	return (void *)poolName;
}

void* allocateFromW3DMemPool(void* /*pool*/, int allocationSize)
{
	return malloc(allocationSize != 0 ? allocationSize : 1);
}

void* allocateFromW3DMemPool(void* /*pool*/, int allocationSize, const char* /*msg*/, int /*unused*/)
{
	return malloc(allocationSize != 0 ? allocationSize : 1);
}

void freeFromW3DMemPool(void* /*pool*/, void* p)
{
	free(p);
}

#ifdef DEBUG_LOGGING

// The debug log goes to the debugger.
DEBUG_EXTERN_C void DebugLog(const char *format, ...)
{
	char buffer[1024];
	va_list args;
	va_start(args, format);
	_vsnprintf(buffer, sizeof(buffer) - 1, format, args);
	va_end(args);
	buffer[sizeof(buffer) - 1] = 0;
	OutputDebugString(buffer);
}

#endif

#ifdef DEBUG_CRASHING

DEBUG_EXTERN_C char* TheCurrentIgnoreCrashPtr = NULL;

// A failed assertion: Abort ends the program, Retry breaks into the debugger, Ignore
// ignores this assertion from now on. Without a dialog (Unix): Abort.
DEBUG_EXTERN_C void DebugCrash(const char *format, ...)
{
	char buffer[1024];
	va_list args;
	va_start(args, format);
	_vsnprintf(buffer, sizeof(buffer) - 1, format, args);
	va_end(args);
	buffer[sizeof(buffer) - 1] = 0;
	OutputDebugString(buffer);
	OutputDebugString("\n");

#ifdef _UNIX
	// No dialog: Abort.
	abort();
#else
	switch (::MessageBoxA(NULL, buffer, "Assertion failed", MB_ABORTRETRYIGNORE | MB_ICONERROR | MB_TASKMODAL)) {
		case IDABORT:
			::ExitProcess(1);
			break;
		case IDRETRY:
			::DebugBreak();
			break;
		case IDIGNORE:
			if (TheCurrentIgnoreCrashPtr != NULL) {
				*TheCurrentIgnoreCrashPtr = 1;
			}
			break;
	}
#endif
}

#endif
