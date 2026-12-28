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

// SDL3GameClient.h ///////////////////////////////////////////////////////////
// The W3D game client with the keyboard and the mouse of SDL3 instead of DirectInput and the
// window messages.
///////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef __SDL3GAMECLIENT_H_
#define __SDL3GAMECLIENT_H_

#include "W3DDevice/GameClient/W3DGameClient.h"
#include "SDL3Device/GameClient/SDL3Keyboard.h"
#include "SDL3Device/GameClient/SDL3Mouse.h"
#ifdef RTS_FFMPEG
#include "VideoDevice/FFmpeg/FFmpegVideoPlayer.h"
#endif

class SDL3GameClient : public W3DGameClient
{
protected:
	virtual Keyboard *createKeyboard( void );		///< factory for the keyboard
	virtual Mouse *createMouse( void );					///< factory for the mouse
#ifdef RTS_FFMPEG
	virtual VideoPlayerInterface *createVideoPlayer( void );	///< factory for the video player
#endif
};

inline Keyboard *SDL3GameClient::createKeyboard( void ) { return NEW SDL3Keyboard; }
inline Mouse *SDL3GameClient::createMouse( void ) { return NEW SDL3Mouse; }
#ifdef RTS_FFMPEG
inline VideoPlayerInterface *SDL3GameClient::createVideoPlayer( void ) { return NEW FFmpegVideoPlayer; }
#endif

#endif // __SDL3GAMECLIENT_H_
