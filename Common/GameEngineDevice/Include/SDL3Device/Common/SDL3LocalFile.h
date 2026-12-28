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

// SDL3LocalFile.h ////////////////////////////////////////////////////////////
// A file on disk (as Win32LocalFile); SDL3LocalFileSystem resolves its path.
///////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef __SDL3LOCALFILE_H
#define __SDL3LOCALFILE_H

#include "Common/LocalFile.h"

class SDL3LocalFile : public LocalFile
{
	// the sizes of Win32LocalFile's pool in MemoryInit.cpp, which doesn't know this one
	MEMORY_POOL_GLUE_WITH_EXPLICIT_CREATE(SDL3LocalFile, "SDL3LocalFile", 1024, 256)
public:
	SDL3LocalFile();
};

#endif // __SDL3LOCALFILE_H
