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

// FFmpegVideoPlayer.cpp //////////////////////////////////////////////////////
// Plays the Bink videos of the games with FFmpeg (RTS_FFMPEG).
///////////////////////////////////////////////////////////////////////////////

#include <stdio.h>
#include <chrono>
#include <vector>

extern "C" {
#include <libavcodec/avcodec.h>
#include <libavformat/avformat.h>
#include <libavutil/imgutils.h>
#include <libswresample/swresample.h>
#include <libswscale/swscale.h>
}

#include "Lib/BaseType.h"
#include "Common/AudioAffect.h"
#include "Common/Debug.h"
#include "Common/File.h"
#include "Common/FileSystem.h"
#include "Common/GameAudio.h"
#include "Common/GameMemory.h"
#include "Common/GlobalData.h"
#include "Common/Registry.h"
#include "VideoDevice/FFmpeg/FFmpegVideoPlayer.h"
#ifdef RTS_MINIAUDIO
#include "MiniAudioDevice/MiniAudioStream.h"
#endif

#define VIDEO_LANG_PATH_FORMAT "Data\\%s\\Movies\\%s.%s"
#define VIDEO_PATH "Data\\Movies"
#define VIDEO_EXT "bik"

#define FILE_BUFFER_SIZE 0x10000

typedef std::chrono::steady_clock Clock;

struct FFmpegVideoData
{
	File *m_file;
	AVIOContext *m_io;
	AVFormatContext *m_format;
	AVCodecContext *m_videoCodec;
	AVCodecContext *m_audioCodec;		///< NULL if the video has no sound, or nothing plays it
	Int m_videoStream;
	Int m_audioStream;
	AVPacket *m_packet;
	AVFrame *m_picture;							///< the last decoded one
	AVFrame *m_sound;
	SwsContext *m_scaler;
	SwrContext *m_resampler;
	std::vector<Real> m_samples;

	Int m_frameCount;
	Int m_frameIndex;								///< the current frame
	Int m_decodedIndex;							///< the frame in m_picture, -1 for none
	double m_frameSeconds;
	Bool m_started;
	Clock::time_point m_startTime;	///< when frame 0 was due
};

//-------------------------------------------------------------------------------------------------
static int readFile( void *opaque, uint8_t *buffer, int size )
{
	const Int read = ((File *)opaque)->read(buffer, size);
	return read > 0 ? read : AVERROR_EOF;
}

//-------------------------------------------------------------------------------------------------
static int64_t seekFile( void *opaque, int64_t offset, int whence )
{
	File *file = (File *)opaque;
	switch (whence & ~AVSEEK_FORCE) {
		case AVSEEK_SIZE: return file->size();
		case SEEK_SET: return file->seek((Int)offset, File::START);
		case SEEK_CUR: return file->seek((Int)offset, File::CURRENT);
		case SEEK_END: return file->seek((Int)offset, File::END);
		default: return AVERROR(EINVAL);
	}
}

#ifdef RTS_MINIAUDIO
//-------------------------------------------------------------------------------------------------
static MiniAudioStream *getAudioStream( void )
{
	return TheAudio ? (MiniAudioStream *)TheAudio->getHandleForBink() : NULL;
}
#endif

//-------------------------------------------------------------------------------------------------
FFmpegVideoStream::FFmpegVideoStream() :
	m_data(NEW FFmpegVideoData())
{
	m_data->m_videoStream = -1;
	m_data->m_audioStream = -1;
	m_data->m_decodedIndex = -1;
}

//-------------------------------------------------------------------------------------------------
FFmpegVideoStream::~FFmpegVideoStream()
{
#ifdef RTS_MINIAUDIO
	if (m_data->m_audioCodec && getAudioStream()) {
		getAudioStream()->close(this);
	}
#endif

	sws_freeContext(m_data->m_scaler);
	swr_free(&m_data->m_resampler);
	av_frame_free(&m_data->m_picture);
	av_frame_free(&m_data->m_sound);
	av_packet_free(&m_data->m_packet);
	avcodec_free_context(&m_data->m_videoCodec);
	avcodec_free_context(&m_data->m_audioCodec);
	avformat_close_input(&m_data->m_format);
	if (m_data->m_io) {
		av_freep(&m_data->m_io->buffer);
		avio_context_free(&m_data->m_io);
	}
	if (m_data->m_file) {
		m_data->m_file->close();
	}
	delete m_data;
}

//-------------------------------------------------------------------------------------------------
Bool FFmpegVideoStream::openDecoder( Int type, Int *streamIndex, AVCodecContext **codec )
{
	const AVCodec *decoder = NULL;
	const Int index = av_find_best_stream(m_data->m_format, (AVMediaType)type, -1, -1, &decoder, 0);
	if (index < 0 || !decoder) {
		return FALSE;
	}

	AVCodecContext *context = avcodec_alloc_context3(decoder);
	if (!context || avcodec_parameters_to_context(context, m_data->m_format->streams[index]->codecpar) < 0
			|| avcodec_open2(context, decoder, NULL) < 0) {
		avcodec_free_context(&context);
		return FALSE;
	}

	*codec = context;
	*streamIndex = index;
	return TRUE;
}

//-------------------------------------------------------------------------------------------------
Bool FFmpegVideoStream::open( File *file, Real volume )
{
	m_data->m_file = file;

	unsigned char *buffer = (unsigned char *)av_malloc(FILE_BUFFER_SIZE);
	m_data->m_io = avio_alloc_context(buffer, FILE_BUFFER_SIZE, 0, file, readFile, NULL, seekFile);
	m_data->m_format = avformat_alloc_context();
	m_data->m_packet = av_packet_alloc();
	m_data->m_picture = av_frame_alloc();
	m_data->m_sound = av_frame_alloc();
	if (!m_data->m_io || !m_data->m_format || !m_data->m_packet || !m_data->m_picture || !m_data->m_sound) {
		return FALSE;
	}

	m_data->m_format->pb = m_data->m_io;
	if (avformat_open_input(&m_data->m_format, NULL, NULL, NULL) < 0 || avformat_find_stream_info(m_data->m_format, NULL) < 0) {
		return FALSE;
	}
	if (!openDecoder(AVMEDIA_TYPE_VIDEO, &m_data->m_videoStream, &m_data->m_videoCodec)) {
		return FALSE;
	}

	const AVStream *video = m_data->m_format->streams[m_data->m_videoStream];
	AVRational rate = video->avg_frame_rate.num > 0 ? video->avg_frame_rate : video->r_frame_rate;
	if (rate.num <= 0 || rate.den <= 0) {
		rate = av_make_q(30, 1);
	}
	m_data->m_frameSeconds = 1.0 / av_q2d(rate);

	// Bink counts the length of its video stream in frames.
	m_data->m_frameCount = (Int)video->nb_frames;
	if (m_data->m_frameCount <= 0 && video->duration > 0) {
		m_data->m_frameCount = (Int)av_rescale_q(video->duration, video->time_base, av_inv_q(rate));
	}
	if (m_data->m_frameCount <= 0) {
		return FALSE;
	}

#ifdef RTS_MINIAUDIO
	MiniAudioStream *audio = getAudioStream();
	if (audio && openDecoder(AVMEDIA_TYPE_AUDIO, &m_data->m_audioStream, &m_data->m_audioCodec)) {
		AVChannelLayout stereo = AV_CHANNEL_LAYOUT_STEREO;
		const Int sampleRate = m_data->m_audioCodec->sample_rate;
		if (swr_alloc_set_opts2(&m_data->m_resampler, &stereo, AV_SAMPLE_FMT_FLT, sampleRate,
					&m_data->m_audioCodec->ch_layout, m_data->m_audioCodec->sample_fmt, sampleRate, 0, NULL) < 0
				|| swr_init(m_data->m_resampler) < 0 || !audio->open(this, sampleRate, volume)) {
			avcodec_free_context(&m_data->m_audioCodec);		// go on without sound
			m_data->m_audioStream = -1;
		}
	}
#endif
	return TRUE;
}

//-------------------------------------------------------------------------------------------------
void FFmpegVideoStream::update( void )
{
}

//-------------------------------------------------------------------------------------------------
Bool FFmpegVideoStream::isFrameReady( void )
{
	if (!m_data->m_started) {
		return TRUE;
	}
	const std::chrono::duration<double> passed = Clock::now() - m_data->m_startTime;
	return passed.count() >= m_data->m_frameIndex * m_data->m_frameSeconds;
}

//-------------------------------------------------------------------------------------------------
void FFmpegVideoStream::frameDecompress( void )
{
	while (m_data->m_decodedIndex < m_data->m_frameIndex) {
		// At a broken end of the file the last picture stays; the index goes on, as the game waits
		// for the last frame.
		if (!decodePicture()) {
			m_data->m_decodedIndex = m_data->m_frameIndex;
			break;
		}
		++m_data->m_decodedIndex;
	}

	if (!m_data->m_started) {
		m_data->m_started = TRUE;
		m_data->m_startTime = Clock::now()
			- std::chrono::duration_cast<Clock::duration>(std::chrono::duration<double>(m_data->m_frameIndex * m_data->m_frameSeconds));
#ifdef RTS_MINIAUDIO
		if (m_data->m_audioCodec && getAudioStream()) {
			getAudioStream()->start(this);
		}
#endif
	}
}

//-------------------------------------------------------------------------------------------------
Bool FFmpegVideoStream::decodePicture( void )
{
	for (;;) {
		const int received = avcodec_receive_frame(m_data->m_videoCodec, m_data->m_picture);
		if (received == 0) {
			return TRUE;
		}
		if (received != AVERROR(EAGAIN)) {
			return FALSE;
		}

		if (av_read_frame(m_data->m_format, m_data->m_packet) < 0) {
			// The end of the file: get out what the decoder still has.
			if (avcodec_send_packet(m_data->m_videoCodec, NULL) < 0) {
				return FALSE;
			}
			continue;
		}

		if (m_data->m_packet->stream_index == m_data->m_videoStream) {
			// A broken packet only costs its picture.
			avcodec_send_packet(m_data->m_videoCodec, m_data->m_packet);
		} else if (m_data->m_audioCodec && m_data->m_packet->stream_index == m_data->m_audioStream) {
			decodeSound();
		}
		av_packet_unref(m_data->m_packet);
	}
}

//-------------------------------------------------------------------------------------------------
void FFmpegVideoStream::decodeSound( void )
{
#ifdef RTS_MINIAUDIO
	MiniAudioStream *audio = getAudioStream();
	if (avcodec_send_packet(m_data->m_audioCodec, m_data->m_packet) < 0) {
		return;
	}
	while (avcodec_receive_frame(m_data->m_audioCodec, m_data->m_sound) == 0) {
		const Int capacity = swr_get_out_samples(m_data->m_resampler, m_data->m_sound->nb_samples);
		if (!audio || capacity <= 0) {
			continue;
		}
		m_data->m_samples.resize(capacity * MiniAudioStream::CHANNELS);
		uint8_t *output = (uint8_t *)&m_data->m_samples[0];
		const Int count = swr_convert(m_data->m_resampler, &output, capacity,
			(const uint8_t **)m_data->m_sound->extended_data, m_data->m_sound->nb_samples);
		if (count > 0) {
			audio->write(this, &m_data->m_samples[0], count);
		}
	}
#endif
}

//-------------------------------------------------------------------------------------------------
void FFmpegVideoStream::frameRender( VideoBuffer *buffer )
{
	if (!buffer || !m_data->m_picture->data[0]) {
		return;
	}

	AVPixelFormat format;
	switch (buffer->format()) {
		case VideoBuffer::TYPE_X8R8G8B8: format = AV_PIX_FMT_BGR0; break;
		case VideoBuffer::TYPE_R8G8B8: format = AV_PIX_FMT_BGR24; break;
		case VideoBuffer::TYPE_R5G6B5: format = AV_PIX_FMT_RGB565LE; break;
		case VideoBuffer::TYPE_X1R5G5B5: format = AV_PIX_FMT_RGB555LE; break;
		default: return;
	}

	const AVFrame *picture = m_data->m_picture;
	SwsContext *scaler = sws_getCachedContext(m_data->m_scaler, picture->width, picture->height, (AVPixelFormat)picture->format,
		buffer->width(), buffer->height(), format, SWS_BILINEAR, NULL, NULL, NULL);
	m_data->m_scaler = scaler;
	if (!scaler) {
		return;
	}
	const int *coefficients = sws_getCoefficients(SWS_CS_DEFAULT);
	sws_setColorspaceDetails(scaler, coefficients, picture->color_range == AVCOL_RANGE_JPEG, coefficients, 1, 0, 1 << 16, 1 << 16);

	UnsignedByte *target = (UnsignedByte *)buffer->lock();
	if (!target) {
		return;
	}
	const Int pitch = buffer->pitch();
	target += buffer->yPos() * pitch + buffer->xPos() * av_get_padded_bits_per_pixel(av_pix_fmt_desc_get(format)) / 8;
	uint8_t *planes[4] = { target, NULL, NULL, NULL };
	const int pitches[4] = { pitch, 0, 0, 0 };
	sws_scale(scaler, picture->data, picture->linesize, 0, picture->height, planes, pitches);
	buffer->unlock();
}

//-------------------------------------------------------------------------------------------------
void FFmpegVideoStream::rewind( void )
{
	av_seek_frame(m_data->m_format, m_data->m_videoStream, 0, AVSEEK_FLAG_BACKWARD);
	avcodec_flush_buffers(m_data->m_videoCodec);
	if (m_data->m_audioCodec) {
		avcodec_flush_buffers(m_data->m_audioCodec);
	}
	m_data->m_frameIndex = 0;
	m_data->m_decodedIndex = -1;
	m_data->m_startTime = Clock::now();
}

//-------------------------------------------------------------------------------------------------
void FFmpegVideoStream::frameNext( void )
{
	if (m_data->m_frameIndex + 1 < m_data->m_frameCount) {
		++m_data->m_frameIndex;
	} else {
		rewind();
		// The first frame follows after the last one had its time.
		m_data->m_startTime += std::chrono::duration_cast<Clock::duration>(std::chrono::duration<double>(m_data->m_frameSeconds));
	}
}

//-------------------------------------------------------------------------------------------------
Int FFmpegVideoStream::frameIndex( void )
{
	return m_data->m_frameIndex;
}

//-------------------------------------------------------------------------------------------------
Int FFmpegVideoStream::frameCount( void )
{
	return m_data->m_frameCount;
}

//-------------------------------------------------------------------------------------------------
/** Pictures build on those before them, so this only sets the frame; frameDecompress() decodes all
	* up to it. */
//-------------------------------------------------------------------------------------------------
void FFmpegVideoStream::frameGoto( Int index )
{
	if (index >= m_data->m_frameCount) {
		index = m_data->m_frameCount - 1;
	}
	if (index < 0) {
		index = 0;
	}
	if (index < m_data->m_decodedIndex) {
		rewind();
	}
	m_data->m_frameIndex = index;
	m_data->m_startTime = Clock::now()
		- std::chrono::duration_cast<Clock::duration>(std::chrono::duration<double>(index * m_data->m_frameSeconds));
}

//-------------------------------------------------------------------------------------------------
Int FFmpegVideoStream::height( void )
{
	return m_data->m_videoCodec->height;
}

//-------------------------------------------------------------------------------------------------
Int FFmpegVideoStream::width( void )
{
	return m_data->m_videoCodec->width;
}

//-------------------------------------------------------------------------------------------------
FFmpegVideoPlayer::FFmpegVideoPlayer()
{
	av_log_set_level(AV_LOG_ERROR);
}

//-------------------------------------------------------------------------------------------------
FFmpegVideoPlayer::~FFmpegVideoPlayer()
{
	deinit();
}

//-------------------------------------------------------------------------------------------------
void FFmpegVideoPlayer::deinit( void )
{
#ifdef RTS_MINIAUDIO
	if (TheAudio) {
		TheAudio->releaseHandleForBink();
	}
#endif
	VideoPlayer::deinit();
}

//-------------------------------------------------------------------------------------------------
VideoStreamInterface *FFmpegVideoPlayer::open( AsciiString movieTitle )
{
	const Video *video = getVideo(movieTitle);
	if (!video) {
		return NULL;
	}

	// The mod, the language, then the videos without speech.
	char path[_MAX_PATH];
	File *file = NULL;
	if (TheGlobalData->m_modDir.isNotEmpty()) {
		snprintf(path, sizeof(path), "%s%s\\%s.%s", TheGlobalData->m_modDir.str(), VIDEO_PATH, video->m_filename.str(), VIDEO_EXT);
		file = TheFileSystem->openFile(path, File::READ | File::BINARY);
	}
	if (!file) {
		snprintf(path, sizeof(path), VIDEO_LANG_PATH_FORMAT, GetRegistryLanguage().str(), video->m_filename.str(), VIDEO_EXT);
		file = TheFileSystem->openFile(path, File::READ | File::BINARY);
	}
	if (!file) {
		snprintf(path, sizeof(path), "%s\\%s.%s", VIDEO_PATH, video->m_filename.str(), VIDEO_EXT);
		file = TheFileSystem->openFile(path, File::READ | File::BINARY);
	}
	if (!file) {
		DEBUG_LOG(("FFmpegVideoPlayer::open - no file for '%s'\n", movieTitle.str()));
		return NULL;
	}

	FFmpegVideoStream *stream = NEW FFmpegVideoStream;
	// As BinkVideoPlayer: 80% of the volume of the speech, which MiniAudioStream has already.
	if (!stream->open(file, 0.8f)) {
		DEBUG_LOG(("FFmpegVideoPlayer::open - cannot play '%s'\n", path));
		delete stream;
		return NULL;
	}

	stream->m_next = m_firstStream;
	stream->m_player = this;
	m_firstStream = stream;
	return stream;
}

//-------------------------------------------------------------------------------------------------
VideoStreamInterface *FFmpegVideoPlayer::load( AsciiString movieTitle )
{
	return open(movieTitle);
}

//-------------------------------------------------------------------------------------------------
void FFmpegVideoPlayer::notifyVideoPlayerOfNewProvider( Bool nowHasValid )
{
#ifdef RTS_MINIAUDIO
	// Each video asks for the audio stream when it opens.
	if (!nowHasValid) {
		TheAudio->releaseHandleForBink();
	}
#endif
}
