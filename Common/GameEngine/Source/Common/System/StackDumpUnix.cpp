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

// StackDumpUnix.cpp //////////////////////////////////////////////////////////
// The stack dumps (StackDump.h) on Unix: with backtrace() of the C library. The names are
// those that the program exports to the dynamic linker; addr2line finds the others from the
// offset in the program.
///////////////////////////////////////////////////////////////////////////////

#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine

#include "Common/StackDump.h"

#include <cxxabi.h>
#include <dlfcn.h>
#include <execinfo.h>

AsciiString g_LastErrorDump;

static void StackDumpDefaultHandler(const char *line)
{
	DEBUG_LOG(("%s", line));
}

void StackDump(void (*callback)(const char*))
{
	void *addresses[64];
	const int count = backtrace(addresses, 64);
	StackDumpFromAddresses(addresses, count, callback);
}

void FillStackAddresses(void **addresses, unsigned int count, unsigned int skip)
{
	const unsigned int MAX_FRAMES = 128;
	void *frames[MAX_FRAMES];
	++skip;	// this function
	const unsigned int depth = (unsigned int)backtrace(frames, (int)min(count + skip, MAX_FRAMES));
	for (unsigned int i = 0; i < count; ++i)
		addresses[i] = (i + skip < depth) ? frames[i + skip] : NULL;
}

void GetFunctionDetails(void *pointer, char *name, char *filename, unsigned int *linenumber, unsigned int *address)
{
	strcpy(name, "<Unknown>");
	strcpy(filename, "<Unknown>");
	*linenumber = 0;
	*address = 0;

	Dl_info info;
	if (!pointer || dladdr(pointer, &info) == 0)
		return;
	if (info.dli_fname)
		snprintf(filename, MAX_PATH, "%s", info.dli_fname);
	*address = (unsigned int)((char *)pointer - (char *)info.dli_fbase);
	if (info.dli_sname) {
		int status = 0;
		char *readable = abi::__cxa_demangle(info.dli_sname, NULL, NULL, &status);
		snprintf(name, MAX_PATH, "%s", readable ? readable : info.dli_sname);
		free(readable);
	}
}

void StackDumpFromAddresses(void **addresses, unsigned int count, void (*callback)(const char*))
{
	if (callback == NULL)
		callback = StackDumpDefaultHandler;

	for (unsigned int i = 0; i < count && addresses[i] != NULL; ++i) {
		char name[MAX_PATH], filename[MAX_PATH], line[3 * MAX_PATH];
		unsigned int linenumber, address;
		GetFunctionDetails(addresses[i], name, filename, &linenumber, &address);
		snprintf(line, sizeof(line), "  %s(+0x%x) : %s %p", filename, address, name, addresses[i]);
		if (g_LastErrorDump.isNotEmpty()) {
			g_LastErrorDump.concat(line);
			g_LastErrorDump.concat("\n");
		}
		callback(line);
		callback("\n");
	}
}
