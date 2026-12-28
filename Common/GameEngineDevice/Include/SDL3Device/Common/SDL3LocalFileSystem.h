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

// SDL3LocalFileSystem.h //////////////////////////////////////////////////////
// The files on disk (as Win32LocalFileSystem). The game names them as on Windows: '\' or '/'
// between the folders, in any case. On Unix osPath() turns such a name into the path of the
// file on disk.
///////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef __SDL3LOCALFILESYSTEM_H
#define __SDL3LOCALFILESYSTEM_H

#include "Common/LocalFileSystem.h"

class SDL3LocalFileSystem : public LocalFileSystem
{
public:
	SDL3LocalFileSystem();
	virtual ~SDL3LocalFileSystem();

	virtual void init();
	virtual void reset();
	virtual void update();

	virtual File * openFile(const Char *filename, Int access = 0);	///< open the given file.
	virtual Bool doesFileExist(const Char *filename) const;					///< does the given file (or folder) exist?

	virtual void getFileListInDirectory(const AsciiString& currentDirectory, const AsciiString& originalDirectory, const AsciiString& searchName, FilenameList &filenameList, Bool searchSubdirectories) const; ///< search for files matching searchName in the given directory, possibly searching its subdirectories.
	virtual Bool getFileInfo(const AsciiString& filename, FileInfo *fileInfo) const;	///< see FileSystem.h

	virtual Bool createDirectory(AsciiString directory);

	/// The path on disk of the file or folder the game calls name. On Windows the name itself;
	/// on Unix with '/' between the folders and each existing part spelled as on disk (ignoring
	/// case). Parts that don't exist yet are kept as written.
	static AsciiString osPath(const AsciiString& name);

	/// Does name match the pattern of FindFirstFile (* and ?), ignoring case?
	static Bool matchesWildcard(const char *name, const char *pattern);
};

#endif // __SDL3LOCALFILESYSTEM_H
