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

// MiniAudioFileSystem.cpp ////////////////////////////////////////////////////
// The files of the game for MiniAudio's resource manager.
//
// MiniAudio opens, reads and closes the files of streams in its job thread, but TheFileSystem is
// not made for more than one thread. It works out as the game waits while a stream is opened
// (ma_sound_init_from_file) and closed (ma_sound_uninit). Only the reads in between run beside
// the game: these come from a RAMFile, which has the whole file and uses nothing but that.
///////////////////////////////////////////////////////////////////////////////

#include <miniaudio.h>

#include "Lib/BaseType.h"
#include "Common/File.h"
#include "Common/FileSystem.h"
#include "MiniAudioDevice/MiniAudioFileSystem.h"

//-------------------------------------------------------------------------------------------------
static ma_result openFile( ma_vfs *, const char *path, ma_uint32 openMode, ma_vfs_file *file )
{
	*file = NULL;
	if (openMode & MA_OPEN_MODE_WRITE) {
		return MA_ACCESS_DENIED;
	}
	if (!TheFileSystem) {
		return MA_INVALID_OPERATION;
	}

	File *opened = TheFileSystem->openFile(path, File::READ | File::BINARY);
	if (!opened) {
		return MA_DOES_NOT_EXIST;
	}
	// Files from a BIG file are one already.
	*file = opened->convertToRAMFile();
	return MA_SUCCESS;
}

//-------------------------------------------------------------------------------------------------
static ma_result closeFile( ma_vfs *, ma_vfs_file file )
{
	((File *)file)->close();		// deletes it, too
	return MA_SUCCESS;
}

//-------------------------------------------------------------------------------------------------
static ma_result readFile( ma_vfs *, ma_vfs_file file, void *buffer, size_t size, size_t *bytesRead )
{
	const Int count = ((File *)file)->read(buffer, (Int)size);
	if (bytesRead) {
		*bytesRead = count > 0 ? count : 0;
	}
	if (count < 0) {
		return MA_IO_ERROR;
	}
	return count == 0 && size > 0 ? MA_AT_END : MA_SUCCESS;
}

//-------------------------------------------------------------------------------------------------
static ma_result seekFile( ma_vfs *, ma_vfs_file file, ma_int64 offset, ma_seek_origin origin )
{
	// RAMFile stops at both ends of the file, as MiniAudio does with files in memory.
	const File::seekMode mode = origin == MA_SEEK_CUR ? File::CURRENT : origin == MA_SEEK_END ? File::END : File::START;
	return ((File *)file)->seek((Int)offset, mode) >= 0 ? MA_SUCCESS : MA_BAD_SEEK;
}

//-------------------------------------------------------------------------------------------------
static ma_result tellFile( ma_vfs *, ma_vfs_file file, ma_int64 *position )
{
	*position = ((File *)file)->position();
	return MA_SUCCESS;
}

//-------------------------------------------------------------------------------------------------
static ma_result getFileInfo( ma_vfs *, ma_vfs_file file, ma_file_info *info )
{
	info->sizeInBytes = ((File *)file)->size();
	return MA_SUCCESS;
}

//-------------------------------------------------------------------------------------------------
void *getMiniAudioFileSystem( void )
{
	// A ma_vfs begins with its callbacks; this one needs nothing else.
	static ma_vfs_callbacks callbacks =
	{
		openFile,
		NULL,				// no wide paths
		closeFile,
		readFile,
		NULL,				// nor writing
		seekFile,
		tellFile,
		getFileInfo
	};
	return &callbacks;
}
