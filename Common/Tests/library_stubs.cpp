/*
**	Command & Conquer Generals(tm)
**	Command & Conquer Generals Zero Hour(tm)
**	The Battle for Middle-earth(tm)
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

// What the engine defines for its libraries, for their tests: the critical sections, the settings
// of the memory pools, the functions of the libraries that need the game and the output of Debug
// builds.

#include <windows.h>

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

#include "Lib/BaseType.h"
#include "Common/CriticalSection.h"
#include "Common/Debug.h"
#include "Common/GameMemory.h"
#include "Common/StackDump.h"
#include "GameLogic/FPUControl.h"
#include <file/ArchiveFileSystem.h>
#include <file/FileSystem.h>
#include <xfer/XferLoad.h>

// As in CriticalSection.cpp: NULL, as the tests have one thread.
CriticalSection *TheDmaCriticalSection = NULL;
CriticalSection *TheMemoryPoolCriticalSection = NULL;
CriticalSection *TheDebugLogCriticalSection = NULL;

// As in filehelp.cpp, without name keys, the original Generals and music.
AsciiString FileSystem::getLookupKey(const Char *filename)
{
	AsciiString key = filename;
	key.toLower();
	return key;
}
void ArchiveFileSystem::loadGeneralsBigFiles(const char *) {}
void ArchiveFileSystem::stopMusic() {}

// As in FPUControl.cpp: the tests of the libraries do not depend on the precision.
void setFPMode() {}

// As in xferhelp.cpp.
void XferLoad::addPostProcessSnapshot(Snapshot *) {}

// As in MemoryInit.cpp.
void userMemoryManagerGetDmaParms(Int *numSubPools, const PoolInitRec **pParms)
{
	static const PoolInitRec pools[] = {
		{ "dmaPool_16", 16, 64, 64 },
		{ "dmaPool_64", 64, 64, 64 },
		{ "dmaPool_256", 256, 64, 64 },
		{ "dmaPool_1024", 1024, 16, 16 },
	};
	*numSubPools = sizeof(pools) / sizeof(pools[0]);
	*pParms = pools;
}

void userMemoryManagerInitPools() {}
void userMemoryAdjustPoolSize(const char *, Int& initialAllocationCount, Int& overflowAllocationCount)
{
	// The pools of the libraries themselves, such as XferBlockData, have no size of their own.
	if (initialAllocationCount <= 0) {
		initialAllocationCount = 32;
		overflowAllocationCount = 32;
	}
}
Bool userMemoryManagerZeroesMemory() { return FALSE; }

#ifdef MEMORYPOOL_DEBUG
Bool userMemoryManagerChecksForLeaks() { return FALSE; }
Int userMemoryManagerGetRandomValue(Int lo, Int) { return lo; }
#endif

#ifdef MEMORYPOOL_STACKTRACE
void FillStackAddresses(void **, unsigned int, unsigned int) {}
void StackDumpFromAddresses(void **, unsigned int, void (*)(const char *)) {}
#endif

#ifdef ALLOW_DEBUG_UTILS
void DebugInit(int) {}
int DebugGetFlags() { return 0; }
void DebugSetFlags(int) {}
#endif

#ifdef DEBUG_LOGGING
void DebugLog(const char *, ...) {}
#endif

#ifdef DEBUG_CRASHING
char *TheCurrentIgnoreCrashPtr = NULL;

void DebugCrash(const char *format, ...)
{
	va_list arguments;
	va_start(arguments, format);
	vfprintf(stderr, format, arguments);
	va_end(arguments);
	abort();
}
#endif
