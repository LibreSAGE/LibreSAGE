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

// MiniAudioStream.h //////////////////////////////////////////////////////////
// Sound that is written piece by piece, for the videos: what AudioManager::getHandleForBink()
// returns with MiniAudioManager. There is one, so the last video that opened it has it.
///////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef __MINIAUDIOSTREAM_H_
#define __MINIAUDIOSTREAM_H_

#include "Lib/BaseType.h"

struct ma_engine;
struct ma_sound;
struct MiniAudioStreamData;

class MiniAudioStream
{
public:

	enum { CHANNELS = 2 };	///< what write() takes: interleaved stereo, 32-bit float

	MiniAudioStream( ma_engine *engine, ma_sound *group );	///< a ma_sound_group, which has the volume of the videos
	~MiniAudioStream();

	Bool open( const void *owner, Int sampleRate, Real volume );					///< takes the stream over, stopped and empty; the volume is within that of the group
	void start( const void *owner );																			///< play what is written
	void write( const void *owner, const Real *frames, Int frameCount );	///< append sound; what does not fit is lost
	void close( const void *owner );																			///< stop, unless another owner took over

private:

	void release( void );

	ma_engine *m_engine;
	ma_sound *m_group;
	MiniAudioStreamData *m_data;		///< NULL while closed
	const void *m_owner;
};

#endif // __MINIAUDIOSTREAM_H_
