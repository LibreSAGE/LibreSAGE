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

// MiniAudioFileSystem.h //////////////////////////////////////////////////////
// The files of the game for MiniAudio's resource manager (its ma_vfs), so that it finds sounds
// in the BIG files as well as on disk.
///////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef __MINIAUDIOFILESYSTEM_H_
#define __MINIAUDIOFILESYSTEM_H_

/// The ma_vfs (which is a void) on top of TheFileSystem. It is read-only and has no state.
void *getMiniAudioFileSystem( void );

#endif // __MINIAUDIOFILESYSTEM_H_
