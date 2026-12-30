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

// FILE: filehelp.cpp /////////////////////////////////////////////////////////////////////////////
// Desc:   The functions of the file systems that need the game. The others are in the file library
//         (Common/Libraries/Source/file), which does not know it.
///////////////////////////////////////////////////////////////////////////////////////////////////

#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine

#include "Common/ArchiveFile.h"
#include "Common/ArchiveFileSystem.h"
#include "Common/AudioAffect.h"
#include "Common/CDManager.h"
#include "Common/File.h"
#include "Common/FileSystem.h"
#include "Common/GameAudio.h"
#include "Common/LocalFileSystem.h"
#include "Common/Registry.h"

//============================================================================
// FileSystem::getLookupKey
//============================================================================
AsciiString FileSystem::getLookupKey(const Char *filename)
{
#ifdef RTS_GAME_ZEROHOUR
	// Zero Hour makes name keys of the files. Their numbers reach the game logic and have to be
	// those of the retail game.
	TheNameKeyGenerator->nameToLowercaseKey(filename);
#endif
	AsciiString key = filename;
	key.toLower();
	return key;
}

//============================================================================
// FileSystem::areMusicFilesOnCD
//============================================================================
Bool FileSystem::areMusicFilesOnCD()
{
#if 1
	return TRUE;	// no CD needed, as in Generals
#else
	if (!TheCDManager) {
		DEBUG_LOG(("FileSystem::areMusicFilesOnCD() - No CD Manager; returning false\n"));
		return FALSE;
	}

	AsciiString cdRoot;
	Int dc = TheCDManager->driveCount();
	for (Int i = 0; i < dc; ++i) {
		DEBUG_LOG(("FileSystem::areMusicFilesOnCD() - checking drive %d\n", i));
		CDDriveInterface *cdi = TheCDManager->getDrive(i);
		if (!cdi) {
			continue;
		}

		cdRoot = cdi->getPath();
		if (!cdRoot.endsWith("\\"))
			cdRoot.concat("\\");
#ifdef RTS_GAME_ZEROHOUR
		cdRoot.concat("genseczh.big");
#else
		cdRoot.concat("gensec.big");
#endif
		DEBUG_LOG(("FileSystem::areMusicFilesOnCD() - checking for %s\n", cdRoot.str()));
		File *musicBig = TheLocalFileSystem->openFile(cdRoot.str());
		if (musicBig)
		{
			DEBUG_LOG(("FileSystem::areMusicFilesOnCD() - found it!\n"));
			musicBig->close();
			return TRUE;
		}
	}
	return FALSE;
#endif
}
//============================================================================
// FileSystem::loadMusicFilesFromCD
//============================================================================
void FileSystem::loadMusicFilesFromCD()
{
	if (!TheCDManager) {
		return;
	}

	AsciiString cdRoot;
	Int dc = TheCDManager->driveCount();
	for (Int i = 0; i < dc; ++i) {
		CDDriveInterface *cdi = TheCDManager->getDrive(i);
		if (!cdi) {
			continue;
		}

		cdRoot = cdi->getPath();
		if (TheArchiveFileSystem->loadBigFilesFromDirectory(cdRoot, MUSIC_BIG)) {
			break;
		}
	}
}

//============================================================================
// FileSystem::unloadMusicFilesFromCD
//============================================================================
void FileSystem::unloadMusicFilesFromCD()
{
	if (!(TheAudio && TheAudio->isMusicPlayingFromCD())) {
		return;
	}

	TheArchiveFileSystem->closeArchiveFile( MUSIC_BIG );
}

//============================================================================
// ArchiveFileSystem::loadMods
//============================================================================
void ArchiveFileSystem::loadMods() {
	if (TheGlobalData->m_modBIG.isNotEmpty())
	{
		ArchiveFile *archiveFile = openArchiveFile(TheGlobalData->m_modBIG.str());

		if (archiveFile != NULL) {
			DEBUG_LOG(("ArchiveFileSystem::loadMods - loading %s into the directory tree.\n", TheGlobalData->m_modBIG.str()));
			loadIntoDirectoryTree(archiveFile, TheGlobalData->m_modBIG, TRUE);
			m_archiveFileMap[TheGlobalData->m_modBIG] = archiveFile;
			DEBUG_LOG(("ArchiveFileSystem::loadMods - %s inserted into the archive file map.\n", TheGlobalData->m_modBIG.str()));
		}
		else
		{
			DEBUG_LOG(("ArchiveFileSystem::loadMods - could not openArchiveFile(%s)\n", TheGlobalData->m_modBIG.str()));
		}
	}

	if (TheGlobalData->m_modDir.isNotEmpty())
	{
#ifdef DEBUG_LOGGING
		Bool ret =
#endif
		loadBigFilesFromDirectory(TheGlobalData->m_modDir, "*.big", TRUE);
		DEBUG_ASSERTLOG(ret, ("loadBigFilesFromDirectory(%s) returned FALSE!\n", TheGlobalData->m_modDir.str()));
	}
}

//============================================================================
// ArchiveFileSystem::loadGeneralsBigFiles
//============================================================================
void ArchiveFileSystem::loadGeneralsBigFiles(const char *generalsDirectory)
{
#ifdef RTS_GAME_ZEROHOUR
	// the original Generals assets from -basedir, if given
	if (generalsDirectory[0] != 0) {
		loadBigFilesFromDirectory(generalsDirectory, "*.big");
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

//============================================================================
// ArchiveFileSystem::stopMusic
//============================================================================
void ArchiveFileSystem::stopMusic()
{
	TheAudio->stopAudio(AudioAffect_Music);
}
