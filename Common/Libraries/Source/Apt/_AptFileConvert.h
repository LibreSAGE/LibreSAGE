/*
**	Command & Conquer Generals(tm)
**	Command & Conquer Generals Zero Hour(tm)
**	The Battle for Middle-earth(tm)
**	Copyright 2025 Electronic Arts Inc.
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

// The .apt and .const files are memory images of the structures of this library, as a 32-bit
// program has them: a pointer is an offset in the file, in a slot of four bytes. In a 64-bit
// program the slots are wider and the structures have another layout, so the files are
// converted before they are resolved.

#ifndef ___APTFILECONVERT_H__
#define ___APTFILECONVERT_H__

#include <stddef.h>
#include <vector>

typedef std::vector<unsigned char> AptFileImage;

// Converts the two files of a movie to the layout of this program. The result is not resolved
// yet: as in the files, it has offsets and numbers of characters where pointers will be.
// Returns false if the files have something that the library does not know.
bool AptFileConvert(const void *pAptData, const void *pConstFile, AptFileImage *pNewAptData, AptFileImage *pNewConstFile);

#endif
