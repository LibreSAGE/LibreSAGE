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

// SDL3BIGFile.cpp ////////////////////////////////////////////////////////////
// A .big archive opened through TheLocalFileSystem (as Win32BIGFile).
///////////////////////////////////////////////////////////////////////////////

#include "SDL3Device/Common/SDL3BIGFile.h"

#include "Common/GameMemory.h"
#include "Common/LocalFileSystem.h"
#include "Common/RAMFile.h"
#include "Common/StreamingArchiveFile.h"

SDL3BIGFile::SDL3BIGFile()
{
}

SDL3BIGFile::~SDL3BIGFile()
{
}

File *SDL3BIGFile::openFile( const Char *filename, Int access )
{
	const ArchivedFileInfo *fileInfo = getArchivedFileInfo(AsciiString(filename));
	if (fileInfo == NULL) {
		return NULL;
	}

	RAMFile *ramFile = NULL;
	if (BitCheck(access, File::STREAMING))
		ramFile = newInstance( StreamingArchiveFile );
	else
		ramFile = newInstance( RAMFile );

	ramFile->deleteOnClose();
	if (ramFile->openFromArchive(m_file, fileInfo->m_filename, fileInfo->m_offset, fileInfo->m_size) == FALSE) {
		ramFile->close();
		return NULL;
	}

	if ((access & File::WRITE) == 0) {
		// requesting read only access. Just return the RAM file.
		return ramFile;
	}

	// whoever is opening this file wants write access, so copy the file to the local disk
	// and return that file pointer.
	File *localFile = TheLocalFileSystem->openFile(filename, access);
	if (localFile != NULL) {
		ramFile->copyDataToFile(localFile);
	}

	ramFile->close();
	return localFile;
}

void SDL3BIGFile::closeAllFiles( void )
{
}

AsciiString SDL3BIGFile::getName( void )
{
	return m_name;
}

AsciiString SDL3BIGFile::getPath( void )
{
	return m_path;
}

void SDL3BIGFile::setSearchPriority( Int new_priority )
{
}

void SDL3BIGFile::close( void )
{
}

Bool SDL3BIGFile::getFileInfo(const AsciiString& filename, FileInfo *fileInfo) const
{
	const ArchivedFileInfo *tempFileInfo = getArchivedFileInfo(filename);
	if (tempFileInfo == NULL) {
		return FALSE;
	}

	// the time stamps are those of the .big file
	TheLocalFileSystem->getFileInfo(AsciiString(m_file->getName()), fileInfo);

	// fill in the size info.  Since the size can't be bigger than a JUNK file, the high Int will always be 0.
	fileInfo->sizeHigh = 0;
	fileInfo->sizeLow = tempFileInfo->m_size;

	return TRUE;
}
