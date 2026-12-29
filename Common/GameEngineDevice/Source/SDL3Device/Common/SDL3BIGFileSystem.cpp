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

// SDL3BIGFileSystem.cpp //////////////////////////////////////////////////////
// The .big archives of the game (as Win32BIGFileSystem).
///////////////////////////////////////////////////////////////////////////////

#include "SDL3Device/Common/SDL3BIGFileSystem.h"

#include <SDL3/SDL_endian.h>
#include <SDL3/SDL_stdinc.h>

#include "Common/AudioAffect.h"
#include "Common/ArchiveFile.h"
#include "Common/File.h"
#include "Common/GameAudio.h"
#include "Common/GameMemory.h"
#include "Common/LocalFileSystem.h"
#include "Common/Registry.h"
#include "SDL3Device/Common/SDL3BIGFile.h"

static const char *BIGFileIdentifier = "BIGF";

// -basedir: a plain buffer, as it is set before the memory manager that AsciiString needs exists.
static char TheGeneralsDirectory[_MAX_PATH];

void SDL3BIGFileSystem::setGeneralsDirectory(const char *dir)
{
	TheGeneralsDirectory[0] = 0;
	size_t length = strlen(dir);
	if (length == 0 || length + 2 > sizeof(TheGeneralsDirectory))
		return;
	SDL_strlcpy(TheGeneralsDirectory, dir, sizeof(TheGeneralsDirectory));
	if (dir[length - 1] != '\\' && dir[length - 1] != '/')
		SDL_strlcat(TheGeneralsDirectory, "\\", sizeof(TheGeneralsDirectory));
}

SDL3BIGFileSystem::SDL3BIGFileSystem() : ArchiveFileSystem()
{
}

SDL3BIGFileSystem::~SDL3BIGFileSystem()
{
}

void SDL3BIGFileSystem::init()
{
	DEBUG_ASSERTCRASH(TheLocalFileSystem != NULL, ("TheLocalFileSystem must be initialized before TheArchiveFileSystem."));
	if (TheLocalFileSystem == NULL) {
		return;
	}

	loadBigFilesFromDirectory("", "*.big");

#ifdef RTS_GAME_ZEROHOUR
	// the original Generals assets from -basedir, if given
	if (TheGeneralsDirectory[0] != 0) {
		loadBigFilesFromDirectory(TheGeneralsDirectory, "*.big");
		return;
	}

	// load original Generals assets
	AsciiString installPath;
	GetStringFromGeneralsRegistry("", "InstallPath", installPath );
	//@todo this will need to be ramped up to a crash for release
#ifndef _INTERNAL
	// had to make this non-internal only, otherwise we can't autobuild
	// GeneralsZH...
	DEBUG_ASSERTCRASH(installPath != "", ("Be 1337! Go install Generals!"));
#endif
	if (installPath!="")
		loadBigFilesFromDirectory(installPath, "*.big");
#endif // RTS_GAME_ZEROHOUR
}

void SDL3BIGFileSystem::reset()
{
}

void SDL3BIGFileSystem::update()
{
}

void SDL3BIGFileSystem::postProcessLoad()
{
}

ArchiveFile * SDL3BIGFileSystem::openArchiveFile(const Char *filename)
{
	File *fp = TheLocalFileSystem->openFile(filename, File::READ | File::BINARY);
	AsciiString archiveFileName;
	archiveFileName = filename;
	archiveFileName.toLower();
	Int archiveFileSize = 0;
	Int numLittleFiles = 0;

	DEBUG_LOG(("SDL3BIGFileSystem::openArchiveFile - opening BIG file %s\n", filename));

	if (fp == NULL) {
		DEBUG_CRASH(("Could not open archive file %s for parsing", filename));
		return NULL;
	}

	char buffer[_MAX_PATH];
	fp->read(buffer, 4); // read the "BIG" at the beginning of the file.
	buffer[4] = 0;
	if (strcmp(buffer, BIGFileIdentifier) != 0) {
		DEBUG_CRASH(("Error reading BIG file identifier in file %s", filename));
		fp->close();
		return NULL;
	}

	// read in the file size (little endian).
	fp->read(&archiveFileSize, 4);
	archiveFileSize = (Int)SDL_Swap32LE((Uint32)archiveFileSize);

	DEBUG_LOG(("SDL3BIGFileSystem::openArchiveFile - size of archive file is %d bytes\n", archiveFileSize));

	// read in the number of files contained in this BIG file (big endian, as the directory).
	fp->read(&numLittleFiles, 4);
	numLittleFiles = (Int)SDL_Swap32BE((Uint32)numLittleFiles);

	DEBUG_LOG(("SDL3BIGFileSystem::openArchiveFile - %d are contained in archive\n", numLittleFiles));

	// seek to the beginning of the directory listing.
	fp->seek(0x10, File::START);

	ArchiveFile *archiveFile = NEW SDL3BIGFile;
	ArchivedFileInfo *fileInfo = NEW ArchivedFileInfo;

	// read in each directory listing.
	for (Int i = 0; i < numLittleFiles; ++i) {
		Int filesize = 0;
		Int fileOffset = 0;
		fp->read(&fileOffset, 4);
		fp->read(&filesize, 4);

		filesize = (Int)SDL_Swap32BE((Uint32)filesize);
		fileOffset = (Int)SDL_Swap32BE((Uint32)fileOffset);

		fileInfo->m_archiveFilename = archiveFileName;
		fileInfo->m_offset = fileOffset;
		fileInfo->m_size = filesize;

		// read in the path name of the file.
		Int pathIndex = -1;
		do {
			++pathIndex;
			if (pathIndex >= (Int)sizeof(buffer) || fp->read(buffer + pathIndex, 1) != 1) {
				DEBUG_CRASH(("Error reading the directory of BIG file %s", filename));
				delete fileInfo;
				delete archiveFile;
				fp->close();
				return NULL;
			}
		} while (buffer[pathIndex] != 0);

		Int filenameIndex = pathIndex;
		while ((filenameIndex >= 0) && (buffer[filenameIndex] != '\\') && (buffer[filenameIndex] != '/')) {
			--filenameIndex;
		}

		fileInfo->m_filename = (char *)(buffer + filenameIndex + 1);
		fileInfo->m_filename.toLower();
		buffer[filenameIndex + 1] = 0;

		AsciiString path;
		path = buffer;

		archiveFile->addFile(path, fileInfo);
	}

	archiveFile->attachFile(fp);

	delete fileInfo;
	fileInfo = NULL;

	// leave fp open as the archive file will be using it.
	return archiveFile;
}

void SDL3BIGFileSystem::closeArchiveFile(const Char *filename)
{
	// Need to close the specified big file
	ArchiveFileMap::iterator it = m_archiveFileMap.find(filename);
	if (it == m_archiveFileMap.end()) {
		return;
	}

	if (SDL_strcasecmp(filename, MUSIC_BIG) == 0) {
		// Stop the current audio
		TheAudio->stopAudio(AudioAffect_Music);

		// No need to turn off other audio, as the lookups will just fail.
	}
	DEBUG_ASSERTCRASH(SDL_strcasecmp(filename, MUSIC_BIG) == 0, ("Attempting to close Archive file '%s', need to add code to handle its shutdown correctly.", filename));

	// may need to do some other processing here first.

	delete (it->second);
	m_archiveFileMap.erase(it);
}

void SDL3BIGFileSystem::closeAllArchiveFiles()
{
}

void SDL3BIGFileSystem::closeAllFiles()
{
}

Bool SDL3BIGFileSystem::loadBigFilesFromDirectory(AsciiString dir, AsciiString fileMask, Bool overwrite)
{
	FilenameList filenameList;
	TheLocalFileSystem->getFileListInDirectory(dir, AsciiString(""), fileMask, filenameList, TRUE);

	Bool actuallyAdded = FALSE;
	FilenameListIter it = filenameList.begin();
	while (it != filenameList.end()) {
		ArchiveFile *archiveFile = openArchiveFile((*it).str());

		if (archiveFile != NULL) {
			DEBUG_LOG(("SDL3BIGFileSystem::loadBigFilesFromDirectory - loading %s into the directory tree.\n", (*it).str()));
			loadIntoDirectoryTree(archiveFile, *it, overwrite);
			m_archiveFileMap[(*it)] = archiveFile;
			DEBUG_LOG(("SDL3BIGFileSystem::loadBigFilesFromDirectory - %s inserted into the archive file map.\n", (*it).str()));
			actuallyAdded = TRUE;
		}

		it++;
	}

	return actuallyAdded;
}
