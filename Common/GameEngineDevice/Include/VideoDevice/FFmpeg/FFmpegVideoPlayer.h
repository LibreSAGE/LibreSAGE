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

// FFmpegVideoPlayer.h ////////////////////////////////////////////////////////
// Plays the Bink videos of the games with FFmpeg (RTS_FFMPEG), for the platforms without Bink.
// The sound of the videos needs MiniAudioManager.
///////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef __FFMPEGVIDEOPLAYER_H_
#define __FFMPEGVIDEOPLAYER_H_

#include "GameClient/VideoPlayer.h"

class File;
class FFmpegVideoPlayer;
struct FFmpegVideoData;

//===============================
// FFmpegVideoStream
//===============================

class FFmpegVideoStream : public VideoStream
{
	friend class FFmpegVideoPlayer;

protected:

	FFmpegVideoStream();															///< only FFmpegVideoPlayer can create these
	virtual ~FFmpegVideoStream();

	Bool open( File *file, Real volume );							///< takes the file over, even if it fails

public:

	virtual void update( void );											///< Update stream
	virtual Bool isFrameReady( void );								///< Is it time for the current frame
	virtual void frameDecompress( void );							///< Decode the current frame
	virtual void frameRender( VideoBuffer *buffer );	///< Render the decoded frame in to buffer
	virtual void frameNext( void );										///< Advance to next frame, from the last to the first
	virtual Int frameIndex( void );										///< Returns zero based index of current frame
	virtual Int frameCount( void );										///< Returns the total number of frames in the stream
	virtual void frameGoto( Int index );							///< Go to the specified frame index
	virtual Int height( void );												///< Return the height of the video
	virtual Int width( void );												///< Return the width of the video

private:

	Bool openDecoder( Int type, Int *streamIndex, struct AVCodecContext **codec );
	Bool decodePicture( void );												///< the next one of the file, with the sound before it
	void decodeSound( void );
	void rewind( void );

	FFmpegVideoData *m_data;
};

//===============================
// FFmpegVideoPlayer
//===============================

class FFmpegVideoPlayer : public VideoPlayer
{
public:

	FFmpegVideoPlayer();
	virtual ~FFmpegVideoPlayer();

	virtual void deinit( void );																		///< Close down player

	virtual VideoStreamInterface *open( AsciiString movieTitle );		///< Open video file for playback
	virtual VideoStreamInterface *load( AsciiString movieTitle );		///< The same as open()

	virtual void notifyVideoPlayerOfNewProvider( Bool nowHasValid );
};

#endif // __FFMPEGVIDEOPLAYER_H_
