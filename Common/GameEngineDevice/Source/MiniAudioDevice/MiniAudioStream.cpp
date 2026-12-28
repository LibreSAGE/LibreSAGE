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

// MiniAudioStream.cpp ////////////////////////////////////////////////////////
// Sound that is written piece by piece, for the videos.
///////////////////////////////////////////////////////////////////////////////

#include <miniaudio.h>

#include "Common/Debug.h"
#include "Common/GameMemory.h"
#include "MiniAudioDevice/MiniAudioStream.h"

// Bink files begin with up to a second of sound before the first picture.
#define STREAM_SECONDS 4

struct MiniAudioStreamData
{
	ma_audio_ring_buffer buffer;		///< lock-free: written by the game, read by the audio thread
	ma_sound sound;
};

//-------------------------------------------------------------------------------------------------
MiniAudioStream::MiniAudioStream( ma_engine *engine, ma_sound *group ) :
	m_engine(engine),
	m_group(group),
	m_data(NULL),
	m_owner(NULL)
{
}

//-------------------------------------------------------------------------------------------------
MiniAudioStream::~MiniAudioStream()
{
	release();
}

//-------------------------------------------------------------------------------------------------
void MiniAudioStream::release( void )
{
	if (m_data) {
		ma_sound_uninit(&m_data->sound);
		ma_audio_ring_buffer_uninit(&m_data->buffer);
		delete m_data;
		m_data = NULL;
	}
	m_owner = NULL;
}

//-------------------------------------------------------------------------------------------------
Bool MiniAudioStream::open( const void *owner, Int sampleRate, Real volume )
{
	release();
	if (!m_engine || sampleRate <= 0) {
		return FALSE;
	}

	MiniAudioStreamData *data = NEW MiniAudioStreamData;
	const ma_audio_ring_buffer_config config = ma_audio_ring_buffer_config_init(ma_format_f32, CHANNELS, sampleRate, sampleRate * STREAM_SECONDS);
	if (ma_audio_ring_buffer_init(&config, &data->buffer) != MA_SUCCESS) {
		delete data;
		return FALSE;
	}

	if (ma_sound_init_from_data_source(m_engine, &data->buffer, MA_SOUND_FLAG_NO_SPATIALIZATION, m_group, NULL, &data->sound) != MA_SUCCESS) {
		ma_audio_ring_buffer_uninit(&data->buffer);
		delete data;
		return FALSE;
	}
	ma_sound_set_volume(&data->sound, volume);

	m_data = data;
	m_owner = owner;
	return TRUE;
}

//-------------------------------------------------------------------------------------------------
void MiniAudioStream::start( const void *owner )
{
	if (m_data && m_owner == owner) {
		ma_sound_start(&m_data->sound);
	}
}

//-------------------------------------------------------------------------------------------------
void MiniAudioStream::write( const void *owner, const Real *frames, Int frameCount )
{
	if (!m_data || m_owner != owner) {
		return;
	}

	ma_uint32 written = 0;
	ma_audio_ring_buffer_write_pcm_frames(&m_data->buffer, frames, frameCount, &written);
	if ((Int)written < frameCount) {
		DEBUG_LOG(("MiniAudioStream::write - the buffer is full, %d frames lost\n", frameCount - (Int)written));
	}
}

//-------------------------------------------------------------------------------------------------
void MiniAudioStream::close( const void *owner )
{
	if (m_owner == owner) {
		release();
	}
}
