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

// MiniAudioManager.cpp ///////////////////////////////////////////////////////
// The audio manager on top of MiniAudio (RTS_MINIAUDIO).
//
// MiniAudio's resource manager loads the files, through MiniAudioFileSystem: sounds at once and
// into its memory, music and speech as streams, piece by piece in its job thread. Each volume of
// the options is that of a sound group.
// MiniAudio decodes and mixes in its own threads. These must not enter the engine, so update()
// looks for sounds at their end instead of being called back.
///////////////////////////////////////////////////////////////////////////////

#include <string.h>

#include <miniaudio.h>

#include "Lib/BaseType.h"
#include "Common/AudioAffect.h"
#include "Common/AudioEventInfo.h"
#include "Common/AudioEventRTS.h"
#include "Common/AudioHandleSpecialValues.h"
#include "Common/AudioRequest.h"
#include "Common/AudioSettings.h"
#include "Common/Debug.h"
#include "Common/File.h"
#include "Common/FileSystem.h"
#include "Common/GameCommon.h"
#include "Common/GameMemory.h"
#include "Common/GameSounds.h"
#include "Common/GlobalData.h"
#include "GameClient/DebugDisplay.h"
#include "GameClient/VideoPlayer.h"
#include "MiniAudioDevice/MiniAudioFileSystem.h"
#include "MiniAudioDevice/MiniAudioManager.h"
#include "MiniAudioDevice/MiniAudioStream.h"

#define PROVIDER_NAME "MiniAudio"
enum { PROVIDER_INDEX = 0, PROVIDER_NONE = 0xFFFFFFFF };

/// Where a sound counts and which rules it follows.
enum MiniAudioType
{
	MAT_2D,				///< interface, unit voices
	MAT_3D,				///< sounds in the world
	MAT_STREAM		///< music and speech
};

/// The sound groups, one for each volume.
enum MiniAudioGroup
{
	MAG_SOUND,
	MAG_SOUND_3D,
	MAG_SPEECH,		///< and the videos
	MAG_MUSIC,
	MAG_COUNT
};

struct MiniPlayingAudio
{
	AudioEventRTS *m_event;
	MiniAudioType m_type;
	MiniAudioGroup m_group;
	AsciiString m_filename;							///< of the portion that plays, empty if none does
	ma_sound m_sound;										///< only with a portion that plays
	ma_uint64 m_lastCursor;							///< position at the last update, to notice music starting over
	Int m_completedLoops;								///< how often the music came to its end
	Int m_framesFaded;
	Bool m_stopped;											///< done, to be released in the next update
	Bool m_requestStop;									///< no further loops
	Bool m_ownsEvent;										///< the event is deleted with this
	Bool m_counted;											///< told SoundManager that it plays

	explicit MiniPlayingAudio( AudioEventRTS *event, MiniAudioType type ) :
		m_event(event),
		m_type(type),
		m_group(type == MAT_2D ? MAG_SOUND : type == MAT_3D ? MAG_SOUND_3D : isMusic() ? MAG_MUSIC : MAG_SPEECH),
		m_lastCursor(0),
		m_completedLoops(0),
		m_framesFaded(0),
		m_stopped(FALSE),
		m_requestStop(FALSE),
		m_ownsEvent(TRUE),
		m_counted(FALSE)
	{
	}

	const AudioEventInfo *getInfo( void ) const { return m_event->getAudioEventInfo(); }
	Bool isMusic( void ) const { return getInfo()->m_soundType == AT_Music; }
	Bool hasSound( void ) const { return !m_filename.isEmpty(); }

	/// Does an AudioAffect mean this?
	Bool isAffectedBy( AudioAffect which ) const
	{
		switch (m_type) {
			case MAT_2D: return BitCheck(which, AudioAffect_Sound) != 0;
			case MAT_3D: return BitCheck(which, AudioAffect_Sound3D) != 0;
			default: return BitCheck(which, isMusic() ? AudioAffect_Music : AudioAffect_Speech) != 0;
		}
	}
};

//-------------------------------------------------------------------------------------------------
static MiniAudioType getSoundType( AudioEventRTS *event )
{
	return event->isPositionalAudio() ? MAT_3D : MAT_2D;
}

//-------------------------------------------------------------------------------------------------
static Real clampVolume( Real volume )
{
	return volume > 0.0f ? volume : 0.0f;
}

//-------------------------------------------------------------------------------------------------
MiniAudioManager::MiniAudioManager() :
	m_engine(NULL),
	m_groups(NULL),
	m_videoStream(NULL),
	m_filesSize(0),
	m_selectedSpeakerType(0)
{
}

//-------------------------------------------------------------------------------------------------
MiniAudioManager::~MiniAudioManager()
{
	closeDevice();

	DEBUG_ASSERTCRASH(this == TheAudio, ("Umm...\n"));
	TheAudio = NULL;
}

#if defined(_DEBUG) || defined(_INTERNAL)
//-------------------------------------------------------------------------------------------------
void MiniAudioManager::audioDebugDisplay( DebugDisplayInterface *dd, void *, FILE *fp )
{
	static const char *typeNames[] = { "2D", "3D", "Stream" };

	char line[512];
	#define PRINT_LINE(args) \
		{ snprintf args; if (dd) dd->printf("%s", line); if (fp) fprintf(fp, "%s", line); }

	PRINT_LINE((line, sizeof(line), "MiniAudio %s, %s\n", MA_VERSION_STRING, m_engine ? "playing" : "no device"));
	PRINT_LINE((line, sizeof(line), "Memory Usage : %d/%d\n", m_filesSize, getAudioSettings()->m_maxCacheSize));
	PRINT_LINE((line, sizeof(line), "Volume: Sound: %d    3DSound: %d    Speech: %d    Music: %d\n",
		REAL_TO_INT(m_soundVolume * 100.0f), REAL_TO_INT(m_sound3DVolume * 100.0f),
		REAL_TO_INT(m_speechVolume * 100.0f), REAL_TO_INT(m_musicVolume * 100.0f)));
	PRINT_LINE((line, sizeof(line), "Playing: %d/%d Sounds    %d/%d 3D Sounds    %d/%d Streams\n",
		countPlaying(MAT_2D), getNum2DSamples(), countPlaying(MAT_3D), getNum3DSamples(),
		countPlaying(MAT_STREAM), getNumStreams()));

	for (MiniPlayingAudioList::const_iterator it = m_playingAudio.begin(); it != m_playingAudio.end(); ++it) {
		const MiniPlayingAudio *playing = *it;
		PRINT_LINE((line, sizeof(line), "%-6s %-24s - (%s) Volume: %d\n", typeNames[playing->m_type],
			playing->m_event->getEventName().str(), playing->m_filename.str(),
			REAL_TO_INT(getEffectiveVolume(playing->m_event) * 100.0f)));
	}

	#undef PRINT_LINE
}
#endif

//-------------------------------------------------------------------------------------------------
void MiniAudioManager::init( void )
{
	AudioManager::init();
	openDevice();
}

//-------------------------------------------------------------------------------------------------
void MiniAudioManager::reset( void )
{
	AudioManager::reset();
	stopAllAudioImmediately();

#ifdef RTS_GAME_ZEROHOUR
	for (std::list<AudioRequest *>::iterator it = m_audioRequests.begin(); it != m_audioRequests.end(); ++it) {
		deleteRequest(*it);
	}
	m_audioRequests.clear();

	// After everything that could still use one of these is gone.
	removeLevelSpecificAudioEventInfos();
#endif
}

//-------------------------------------------------------------------------------------------------
void MiniAudioManager::update( void )
{
	AudioManager::update();
	setDeviceListenerPosition();
	adjustGroupVolumes();
	processRequestList();
	processPlayingList();
	processFadingList();
}

//-------------------------------------------------------------------------------------------------
void MiniAudioManager::openDevice( void )
{
	if (!TheGlobalData->m_audioOn || m_engine) {
		return;
	}

	m_selectedSpeakerType = translateSpeakerTypeToUnsignedInt(m_preferredSpeaker);

	ma_engine_config config = ma_engine_config_init();
	config.listenerCount = 1;
	config.resourceManagerConfig.pVFS = getMiniAudioFileSystem();

	m_engine = NEW ma_engine;
	ma_result result = ma_engine_init(&config, m_engine);
	if (result == MA_SUCCESS) {
		m_groups = NEW ma_sound_group[MAG_COUNT];
		Int count = 0;
		while (count < MAG_COUNT && result == MA_SUCCESS) {
			result = ma_sound_group_init(m_engine, MA_SOUND_FLAG_NO_PITCH | MA_SOUND_FLAG_NO_SPATIALIZATION, NULL, &m_groups[count]);
			if (result == MA_SUCCESS) {
				++count;
			}
		}
		if (result != MA_SUCCESS) {
			while (count > 0) {
				ma_sound_group_uninit(&m_groups[--count]);
			}
			delete [] m_groups;
			m_groups = NULL;
			ma_engine_uninit(m_engine);
		}
	}
	if (result != MA_SUCCESS) {
		// if we couldn't open a device, turn sound off (fail silently)
		DEBUG_LOG(("MiniAudioManager::openDevice - no audio device: %s\n", ma_result_description(result)));
		delete m_engine;
		m_engine = NULL;
		setOn(false, AudioAffect_All);
	} else {
		ma_engine_listener_set_world_up(m_engine, 0, 0.0f, 0.0f, 1.0f);
		adjustGroupVolumes();
		if (TheVideoPlayer) {
			TheVideoPlayer->notifyVideoPlayerOfNewProvider(TRUE);
		}
	}

	// Now that we're all done, update the cached variables so that everything is in sync.
	refreshCachedVariables();
}

//-------------------------------------------------------------------------------------------------
void MiniAudioManager::closeDevice( void )
{
	stopAllAudioImmediately();

	if (m_engine) {
		if (TheVideoPlayer) {
			TheVideoPlayer->notifyVideoPlayerOfNewProvider(FALSE);
		}
		releaseHandleForBink();
		freeCachedFiles(0);

		for (Int i = 0; i < MAG_COUNT; ++i) {
			ma_sound_group_uninit(&m_groups[i]);
		}
		delete [] m_groups;
		m_groups = NULL;

		ma_engine_uninit(m_engine);
		delete m_engine;
		m_engine = NULL;
	}
}

//-------------------------------------------------------------------------------------------------
void *MiniAudioManager::getDevice( void )
{
	return m_engine;
}

//-------------------------------------------------------------------------------------------------
void MiniAudioManager::stopAudio( AudioAffect which )
{
	for (MiniPlayingAudioList::iterator it = m_playingAudio.begin(); it != m_playingAudio.end(); ++it) {
		MiniPlayingAudio *playing = *it;
		if (playing->isAffectedBy(which)) {
			stopPortion(playing);
			playing->m_stopped = TRUE;	// it will be cleaned up on the next update
		}
	}
}

//-------------------------------------------------------------------------------------------------
void MiniAudioManager::pauseAudio( AudioAffect which )
{
	// Not the sound groups: what starts from now on is to be heard, for example the menu sounds.
	for (MiniPlayingAudioList::iterator it = m_playingAudio.begin(); it != m_playingAudio.end(); ++it) {
		if ((*it)->hasSound() && (*it)->isAffectedBy(which)) {
			ma_sound_stop(&(*it)->m_sound);
		}
	}

	//Get rid of PLAY audio requests when pausing audio.
	std::list<AudioRequest *>::iterator ait;
	for (ait = m_audioRequests.begin(); ait != m_audioRequests.end(); /* empty */) {
		if ((*ait)->m_request == AR_Play) {
			deleteRequest(*ait);
			ait = m_audioRequests.erase(ait);
		} else {
			++ait;
		}
	}
}

//-------------------------------------------------------------------------------------------------
void MiniAudioManager::resumeAudio( AudioAffect which )
{
	for (MiniPlayingAudioList::iterator it = m_playingAudio.begin(); it != m_playingAudio.end(); ++it) {
		// Starting a sound that is at its end would play it again.
		if ((*it)->hasSound() && (*it)->isAffectedBy(which) && !ma_sound_at_end(&(*it)->m_sound)) {
			ma_sound_start(&(*it)->m_sound);
		}
	}
}

//-------------------------------------------------------------------------------------------------
void MiniAudioManager::pauseAmbient( Bool shouldPause )
{
	// Nor does MilesAudioManager.
}

#ifndef RTS_GAME_ZEROHOUR
//-------------------------------------------------------------------------------------------------
void MiniAudioManager::stopAllAmbientsBy( Object *obj )
{
	// Nor does MilesAudioManager.
}

//-------------------------------------------------------------------------------------------------
void MiniAudioManager::stopAllAmbientsBy( Drawable *draw )
{
	// Nor does MilesAudioManager.
}
#endif

//-------------------------------------------------------------------------------------------------
/** Release the audio of a type with a handle at once. */
//-------------------------------------------------------------------------------------------------
Bool MiniAudioManager::releaseHandle( MiniPlayingAudioList &list, AudioHandle handle, Int type )
{
	for (MiniPlayingAudioList::iterator it = list.begin(); it != list.end(); ++it) {
		MiniPlayingAudio *playing = *it;
		if (playing->m_type == type && playing->m_event->getPlayingHandle() == handle) {
			list.erase(it);
			releasePlayingAudio(playing);
			return TRUE;
		}
	}
	return FALSE;
}

//-------------------------------------------------------------------------------------------------
/** Play an event, which belongs to this from now on. */
//-------------------------------------------------------------------------------------------------
void MiniAudioManager::playAudioEvent( AudioEventRTS *event )
{
	const AudioEventInfo *info = event->getAudioEventInfo();
	if (!info || !m_engine) {
		releaseAudioEventRTS(event);
		return;
	}

	const MiniAudioType type = info->m_soundType == AT_SoundEffect ? getSoundType(event) : MAT_STREAM;
	const Bool stopsSpeech = info->m_soundType == AT_Streaming && event->getUninterruptable();
	if (stopsSpeech) {
		stopAllSpeech();
	}

	// An event that replaces another one plays only if that one is still there.
	const AudioHandle handleToKill = event->getHandleToKill();
	Bool canPlay = !handleToKill || releaseHandle(m_playingAudio, handleToKill, type);

	// If all channels are in use, take that of the least important sound below this one.
	if (canPlay && type != MAT_STREAM) {
		const Int channels = type == MAT_3D ? getNum3DSamples() : getNum2DSamples();
		canPlay = countPlaying(type) < channels || killLowestPrioritySound(event);
	}

	MiniPlayingAudio *playing = NEW MiniPlayingAudio(event, type);
	if (!canPlay || !startPortion(playing)) {
		releasePlayingAudio(playing);
		return;
	}

	if (type == MAT_2D) {
		m_sound->notifyOf2DSampleStart();
		playing->m_counted = TRUE;
	} else if (type == MAT_3D) {
		m_sound->notifyOf3DSampleStart();
		playing->m_counted = TRUE;
	} else if (stopsSpeech) {
		setDisallowSpeech(TRUE);
	}
	m_playingAudio.push_back(playing);
}

//-------------------------------------------------------------------------------------------------
/** Start the portion of the event that is next (the attack, the sound itself or the decay).
	* Returns FALSE if there is nothing to play. */
//-------------------------------------------------------------------------------------------------
Bool MiniAudioManager::startPortion( MiniPlayingAudio *playing )
{
	stopPortion(playing);
	if (!m_engine) {
		return FALSE;
	}

	AudioEventRTS *event = playing->m_event;
	const AudioEventInfo *info = event->getAudioEventInfo();

	const Coord3D *pos = NULL;
	if (playing->m_type == MAT_3D) {
		pos = event->getCurrentPosition();
		if (!pos) {
			return FALSE;
		}
	}

	AsciiString name;
	if (playing->m_type == MAT_STREAM) {
		name = event->getFilename();
	} else {
		switch (event->getNextPlayPortion()) {
			case PP_Attack: name = event->getAttackFilename(); break;
			case PP_Sound: name = event->getFilename(); break;
			case PP_Decay: name = event->getDecayFilename(); break;
			default: return FALSE;
		}
	}

	if (name.isEmpty()) {
		return FALSE;
	}

	// Music starts over until it is stopped. So does a sound that repeats the same file without
	// an end or a pause; MiniAudio does that without the gap until the next update.
	const Bool repeatsForever = playing->m_type != MAT_STREAM && event->getNextPlayPortion() == PP_Sound
		&& (info->m_control & AC_LOOP) && info->m_loopCount == 0 && info->m_sounds.size() == 1 && info->m_soundsMorning.empty()
		&& info->m_soundsEvening.empty() && info->m_soundsNight.empty() && info->m_delayMax <= 0;

	ma_uint32 flags = pos ? 0 : MA_SOUND_FLAG_NO_SPATIALIZATION;
	if (playing->m_group == MAG_MUSIC || (repeatsForever && !playing->m_requestStop)) {
		flags |= MA_SOUND_FLAG_LOOPING;
	}
	if (playing->m_type == MAT_STREAM) {
		// Nobody asks for the length, for which MiniAudio would go through the whole file.
		flags |= MA_SOUND_FLAG_STREAM | MA_SOUND_FLAG_UNKNOWN_LENGTH;
	} else if (!cacheFile(name)) {
		return FALSE;
	}

	const ma_result result = ma_sound_init_from_file(m_engine, name.str(), flags, &m_groups[playing->m_group], NULL, &playing->m_sound);
	if (result != MA_SUCCESS) {
		DEBUG_LOG(("MiniAudioManager - cannot play '%s': %s\n", name.str(), ma_result_description(result)));
		return FALSE;
	}
	playing->m_filename = name;
	playing->m_lastCursor = 0;

	ma_uint32 channels = 1;
	if (pos && ma_sound_get_data_format(&playing->m_sound, NULL, &channels, NULL, NULL, 0) == MA_SUCCESS && channels > 1) {
		// As Miles, which plays only mono sounds in the world.
		DEBUG_LOG(("Requested Positional Play of audio '%s', but it is in stereo.\n", name.str()));
		stopPortion(playing);
		return FALSE;
	}

	if (pos) {
		Real minDistance = info->m_minDistance;
		Real maxDistance = info->m_maxDistance;
		if (info->m_type & ST_GLOBAL) {
			minDistance = INT_TO_REAL(getAudioSettings()->m_globalMinRange);
			maxDistance = INT_TO_REAL(getAudioSettings()->m_globalMaxRange);
		}
		if (minDistance < 1.0f) {
			minDistance = 1.0f;
		}
		if (maxDistance < minDistance) {
			maxDistance = minDistance;
		}
		// The volume halves with twice the distance, as in getEffectiveVolume().
		ma_sound_set_attenuation_model(&playing->m_sound, ma_attenuation_model_inverse, NULL);
		ma_sound_set_min_distance(&playing->m_sound, minDistance);
		ma_sound_set_max_distance(&playing->m_sound, maxDistance);
		ma_sound_set_doppler_factor(&playing->m_sound, 0.0f);
		ma_sound_set_position(&playing->m_sound, pos->x, pos->y, pos->z);
		/// @todo m_lowPassFreq: Miles muffles sounds outside of the screen with it.
	}

	if (playing->m_type != MAT_STREAM && event->getPitchShift() > 0.0f) {
		ma_sound_set_pitch(&playing->m_sound, event->getPitchShift());
	}

	adjustPlayingVolume(playing);
	ma_sound_start(&playing->m_sound);
	return TRUE;
}

//-------------------------------------------------------------------------------------------------
void MiniAudioManager::stopPortion( MiniPlayingAudio *playing )
{
	if (playing->hasSound()) {
		// Waits for the threads of MiniAudio to let go of it.
		ma_sound_uninit(&playing->m_sound);
		playing->m_filename.clear();
	}
}

//-------------------------------------------------------------------------------------------------
Bool MiniAudioManager::startNextLoop( MiniPlayingAudio *playing )
{
	AudioEventRTS *event = playing->m_event;
	if (playing->m_requestStop || !event->hasMoreLoops()) {
		return FALSE;
	}

	// generate a new filename, and test to see whether we can play with it now
	event->generateFilename();
	if (event->getDelay() > MSEC_PER_LOGICFRAME_REAL) {
		// This one is done, the event goes on as a new request.
		stopPortion(playing);
		playing->m_ownsEvent = FALSE;
		playing->m_requestStop = TRUE;
		playing->m_stopped = TRUE;

		AudioRequest *req = allocateAudioRequest(true);
		req->m_pendingEvent = event;
		req->m_requiresCheckForSample = true;
		appendAudioRequest(req);
		return TRUE;
	}

	return startPortion(playing);
}

//-------------------------------------------------------------------------------------------------
/** A portion came to its end: go on with the next loop or portion, or stop. */
//-------------------------------------------------------------------------------------------------
void MiniAudioManager::portionCompleted( MiniPlayingAudio *playing )
{
	AudioEventRTS *event = playing->m_event;

	if (getDisallowSpeech() && playing->getInfo()->m_soundType == AT_Streaming) {
		setDisallowSpeech(FALSE);
	}

	if (playing->m_type != MAT_STREAM) {
		if (playing->getInfo()->m_control & AC_LOOP) {
			if (event->getNextPlayPortion() == PP_Attack) {
				event->setNextPlayPortion(PP_Sound);
			}
			if (event->getNextPlayPortion() == PP_Sound) {
				// First, decrease the loop count, then try to start the next loop.
				event->decreaseLoopCount();
				if (startNextLoop(playing)) {
					return;
				}
			}
		}

		event->advanceNextPlayPortion();
		if (event->getNextPlayPortion() != PP_Done && startPortion(playing)) {
			return;
		}
	}

	playing->m_stopped = TRUE;
}

//-------------------------------------------------------------------------------------------------
void MiniAudioManager::releasePlayingAudio( MiniPlayingAudio *playing )
{
	if (playing->m_counted) {
		if (playing->m_type == MAT_2D) {
			m_sound->notifyOf2DSampleCompletion();
		} else {
			m_sound->notifyOf3DSampleCompletion();
		}
	}

	stopPortion(playing);
	if (playing->m_ownsEvent) {
		releaseAudioEventRTS(playing->m_event);
	}
	delete playing;
}

//-------------------------------------------------------------------------------------------------
void MiniAudioManager::stopAudioEvent( AudioHandle handle )
{
	if (handle == AHSV_StopTheMusic || handle == AHSV_StopTheMusicFade) {
		// for music, just find the currently playing music stream and kill it.
		MiniPlayingAudio *music = findMusic();
		if (music) {
			m_playingAudio.remove(music);
			if (handle == AHSV_StopTheMusicFade) {
				m_fadingAudio.push_back(music);
			} else {
				releasePlayingAudio(music);
			}
		}
		return;
	}

	for (MiniPlayingAudioList::iterator it = m_playingAudio.begin(); it != m_playingAudio.end(); ++it) {
		MiniPlayingAudio *playing = *it;
		if (playing->m_event->getPlayingHandle() != handle) {
			continue;
		}

		playing->m_requestStop = TRUE;
		if (playing->m_type == MAT_STREAM) {
			portionCompleted(playing);
		} else if (playing->hasSound()) {
			// Sounds play to their end, and their decay after that.
			ma_sound_set_looping(&playing->m_sound, MA_FALSE);
		}
		return;
	}
}

//-------------------------------------------------------------------------------------------------
void MiniAudioManager::killAudioEventImmediately( AudioHandle audioEvent )
{
	//First look for it in the request list.
	std::list<AudioRequest *>::iterator ait;
	for (ait = m_audioRequests.begin(); ait != m_audioRequests.end(); ++ait) {
		AudioRequest *req = *ait;
		if (req->m_request == AR_Play && req->m_usePendingEvent && req->m_pendingEvent->getPlayingHandle() == audioEvent) {
			deleteRequest(req);
			m_audioRequests.erase(ait);
			return;
		}
	}

	if (!releaseHandle(m_playingAudio, audioEvent, MAT_3D) && !releaseHandle(m_playingAudio, audioEvent, MAT_2D)) {
		releaseHandle(m_playingAudio, audioEvent, MAT_STREAM);
	}
}

//-------------------------------------------------------------------------------------------------
static void takeAll( MiniPlayingAudioList &from, MiniPlayingAudioList &to )
{
	to.splice(to.end(), from);
}

//-------------------------------------------------------------------------------------------------
void MiniAudioManager::stopAllAudioImmediately( void )
{
	MiniPlayingAudioList all;
	takeAll(m_playingAudio, all);
	takeAll(m_fadingAudio, all);
	takeAll(m_forcePlayedAudio, all);
	for (MiniPlayingAudioList::iterator it = all.begin(); it != all.end(); ++it) {
		releasePlayingAudio(*it);
	}
}

//-------------------------------------------------------------------------------------------------
void MiniAudioManager::stopAllSpeech( void )
{
	for (MiniPlayingAudioList::iterator it = m_playingAudio.begin(); it != m_playingAudio.end(); /* empty */) {
		MiniPlayingAudio *playing = *it;
		if (playing->getInfo()->m_soundType == AT_Streaming) {
			it = m_playingAudio.erase(it);
			releasePlayingAudio(playing);
		} else {
			++it;
		}
	}
}

//-------------------------------------------------------------------------------------------------
Int MiniAudioManager::countPlaying( Int type ) const
{
	Int count = 0;
	for (MiniPlayingAudioList::const_iterator it = m_playingAudio.begin(); it != m_playingAudio.end(); ++it) {
		if ((*it)->m_type == type) {
			++count;
		}
	}
	return count;
}

//-------------------------------------------------------------------------------------------------
MiniPlayingAudio *MiniAudioManager::findMusic( void ) const
{
	for (MiniPlayingAudioList::const_iterator it = m_playingAudio.begin(); it != m_playingAudio.end(); ++it) {
		if ((*it)->isMusic()) {
			return *it;
		}
	}
	return NULL;
}

//-------------------------------------------------------------------------------------------------
void MiniAudioManager::adjustGroupVolumes( void )
{
	if (m_groups) {
		ma_sound_group_set_volume(&m_groups[MAG_SOUND], clampVolume(m_soundVolume));
		ma_sound_group_set_volume(&m_groups[MAG_SOUND_3D], clampVolume(m_sound3DVolume));
		ma_sound_group_set_volume(&m_groups[MAG_SPEECH], clampVolume(m_speechVolume));
		ma_sound_group_set_volume(&m_groups[MAG_MUSIC], clampVolume(m_musicVolume));
	}
	m_volumeHasChanged = false;
}

//-------------------------------------------------------------------------------------------------
void MiniAudioManager::adjustPlayingVolume( MiniPlayingAudio *playing )
{
	if (playing->hasSound()) {
		// MiniAudio adds the volume of the group and the distance.
		ma_sound_set_volume(&playing->m_sound, clampVolume(playing->m_event->getVolume() * playing->m_event->getVolumeShift()));
	}
}

//-------------------------------------------------------------------------------------------------
Real MiniAudioManager::getEffectiveVolume( AudioEventRTS *event ) const
{
	const AudioEventInfo *info = event->getAudioEventInfo();
	const Real volume = event->getVolume() * event->getVolumeShift();
	if (info->m_soundType == AT_Music) {
		return volume * m_musicVolume;
	}
	if (info->m_soundType == AT_Streaming) {
		return volume * m_speechVolume;
	}
	if (!event->isPositionalAudio()) {
		return volume * m_soundVolume;
	}

	const Coord3D *pos = event->getCurrentPosition();
	if (!pos) {
		return volume * m_sound3DVolume;
	}

	Real minDistance = info->m_minDistance;
	Real maxDistance = info->m_maxDistance;
	if (info->m_type & ST_GLOBAL) {
		minDistance = INT_TO_REAL(getAudioSettings()->m_globalMinRange);
		maxDistance = INT_TO_REAL(getAudioSettings()->m_globalMaxRange);
	}

	Coord3D offset = m_listenerPosition;
	offset.sub(pos);
	const Real distance = offset.length();
	if (distance >= maxDistance) {
		return 0.0f;
	}
	return volume * m_sound3DVolume * (distance > minDistance ? minDistance / distance : 1.0f);
}

//-------------------------------------------------------------------------------------------------
void MiniAudioManager::nextMusicTrack( void )
{
	const MiniPlayingAudio *music = findMusic();
	AsciiString trackName;
	if (music) {
		trackName = music->m_event->getEventName();
	}

	// Stop currently playing music
	removeAudioEvent(AHSV_StopTheMusic);

	AudioEventRTS newTrack(nextTrackName(trackName));
	addAudioEvent(&newTrack);
}

//-------------------------------------------------------------------------------------------------
void MiniAudioManager::prevMusicTrack( void )
{
	const MiniPlayingAudio *music = findMusic();
	AsciiString trackName;
	if (music) {
		trackName = music->m_event->getEventName();
	}

	// Stop currently playing music
	removeAudioEvent(AHSV_StopTheMusic);

	AudioEventRTS newTrack(prevTrackName(trackName));
	addAudioEvent(&newTrack);
}

//-------------------------------------------------------------------------------------------------
Bool MiniAudioManager::isMusicPlaying( void ) const
{
	return findMusic() != NULL;
}

//-------------------------------------------------------------------------------------------------
Bool MiniAudioManager::hasMusicTrackCompleted( const AsciiString& trackName, Int numberOfTimes ) const
{
	for (MiniPlayingAudioList::const_iterator it = m_playingAudio.begin(); it != m_playingAudio.end(); ++it) {
		const MiniPlayingAudio *playing = *it;
		if (playing->isMusic() && playing->m_event->getEventName() == trackName && playing->m_completedLoops >= numberOfTimes) {
			return TRUE;
		}
	}
	return FALSE;
}

//-------------------------------------------------------------------------------------------------
AsciiString MiniAudioManager::getMusicTrackName( void ) const
{
	// First check the requests. If there's one there, then report that as the currently playing track.
	std::list<AudioRequest *>::const_iterator ait;
	for (ait = m_audioRequests.begin(); ait != m_audioRequests.end(); ++ait) {
		const AudioRequest *req = *ait;
		if (req->m_request == AR_Play && req->m_usePendingEvent
				&& req->m_pendingEvent->getAudioEventInfo()->m_soundType == AT_Music) {
			return req->m_pendingEvent->getEventName();
		}
	}

	const MiniPlayingAudio *music = findMusic();
	return music ? music->m_event->getEventName() : AsciiString::TheEmptyString;
}

//-------------------------------------------------------------------------------------------------
Bool MiniAudioManager::isCurrentlyPlaying( AudioHandle handle )
{
	for (MiniPlayingAudioList::const_iterator it = m_playingAudio.begin(); it != m_playingAudio.end(); ++it) {
		if ((*it)->m_event->getPlayingHandle() == handle) {
			return TRUE;
		}
	}

	// if something is requested, it is also considered playing
	std::list<AudioRequest *>::const_iterator ait;
	for (ait = m_audioRequests.begin(); ait != m_audioRequests.end(); ++ait) {
		if ((*ait)->m_usePendingEvent && (*ait)->m_pendingEvent->getPlayingHandle() == handle) {
			return TRUE;
		}
	}
	return FALSE;
}

//-------------------------------------------------------------------------------------------------
void MiniAudioManager::notifyOfAudioCompletion( UnsignedInt audioCompleted, UnsignedInt flags )
{
}

//-------------------------------------------------------------------------------------------------
UnsignedInt MiniAudioManager::getProviderCount( void ) const
{
	return m_engine ? 1 : 0;
}

//-------------------------------------------------------------------------------------------------
AsciiString MiniAudioManager::getProviderName( UnsignedInt providerNum ) const
{
	return providerNum < getProviderCount() ? AsciiString(PROVIDER_NAME) : AsciiString::TheEmptyString;
}

//-------------------------------------------------------------------------------------------------
UnsignedInt MiniAudioManager::getProviderIndex( AsciiString providerName ) const
{
	return m_engine && providerName == PROVIDER_NAME ? PROVIDER_INDEX : PROVIDER_NONE;
}

//-------------------------------------------------------------------------------------------------
void MiniAudioManager::selectProvider( UnsignedInt providerNdx )
{
}

//-------------------------------------------------------------------------------------------------
void MiniAudioManager::unselectProvider( void )
{
}

//-------------------------------------------------------------------------------------------------
UnsignedInt MiniAudioManager::getSelectedProvider( void ) const
{
	return m_engine ? PROVIDER_INDEX : PROVIDER_NONE;
}

//-------------------------------------------------------------------------------------------------
/** Only remembered: MiniAudio uses the speakers as the system has them. */
//-------------------------------------------------------------------------------------------------
void MiniAudioManager::setSpeakerType( UnsignedInt speakerType )
{
	m_selectedSpeakerType = speakerType;
}

//-------------------------------------------------------------------------------------------------
UnsignedInt MiniAudioManager::getSpeakerType( void )
{
	return m_selectedSpeakerType;
}

//-------------------------------------------------------------------------------------------------
UnsignedInt MiniAudioManager::getNum2DSamples( void ) const
{
	return m_engine ? getAudioSettings()->m_sampleCount2D : 0;
}

//-------------------------------------------------------------------------------------------------
UnsignedInt MiniAudioManager::getNum3DSamples( void ) const
{
	return m_engine ? getAudioSettings()->m_sampleCount3D : 0;
}

//-------------------------------------------------------------------------------------------------
UnsignedInt MiniAudioManager::getNumStreams( void ) const
{
	return m_engine ? getAudioSettings()->m_streamCount : 0;
}

//-------------------------------------------------------------------------------------------------
/** Do as many sounds of this event play as its limit allows? Sets the handle to kill of the event
	* if it takes the place of the oldest one. */
//-------------------------------------------------------------------------------------------------
Bool MiniAudioManager::doesViolateLimit( AudioEventRTS *event ) const
{
	const Int limit = event->getAudioEventInfo()->m_limit;
	if (limit == 0) {
		return FALSE;
	}

	Int playingCount = 0;
	const MiniAudioType type = getSoundType(event);
	for (MiniPlayingAudioList::const_iterator it = m_playingAudio.begin(); it != m_playingAudio.end(); ++it) {
		if ((*it)->m_type == type && (*it)->m_event->getEventName() == event->getEventName()) {
			if (playingCount == 0) {
				// This is the oldest audio of this type playing.
				event->setHandleToKill((*it)->m_event->getPlayingHandle());
			}
			++playingCount;
		}
	}

	// Also check the request list in case we've requested to play this sound.
	Int requestCount = 0;
	std::list<AudioRequest *>::const_iterator ait;
	for (ait = m_audioRequests.begin(); ait != m_audioRequests.end(); ++ait) {
		if ((*ait)->m_usePendingEvent && (*ait)->m_pendingEvent->getEventName() == event->getEventName()) {
			++requestCount;
		}
	}

	if (playingCount + requestCount < limit) {
		event->setHandleToKill(0);
		return FALSE;
	}

	// An interrupting event replaces the oldest one. The requests of this frame are no old sounds
	// it could replace, so if these alone reach the limit, it does not play.
	return !((event->getAudioEventInfo()->m_control & AC_INTERRUPT) && requestCount < limit);
}

//-------------------------------------------------------------------------------------------------
Bool MiniAudioManager::isPlayingAlready( AudioEventRTS *event ) const
{
	const MiniAudioType type = getSoundType(event);
	for (MiniPlayingAudioList::const_iterator it = m_playingAudio.begin(); it != m_playingAudio.end(); ++it) {
		if ((*it)->m_type == type && (*it)->m_event->getEventName() == event->getEventName()) {
			return TRUE;
		}
	}
	return FALSE;
}

//-------------------------------------------------------------------------------------------------
Bool MiniAudioManager::isObjectPlayingVoice( UnsignedInt objID ) const
{
	if (objID == 0) {
		return FALSE;
	}

	for (MiniPlayingAudioList::const_iterator it = m_playingAudio.begin(); it != m_playingAudio.end(); ++it) {
		const MiniPlayingAudio *playing = *it;
		if (playing->m_type != MAT_STREAM && playing->m_event->getObjectID() == objID && (playing->getInfo()->m_type & ST_VOICE)) {
			return TRUE;
		}
	}
	return FALSE;
}

//-------------------------------------------------------------------------------------------------
Bool MiniAudioManager::isPlayingLowerPriority( AudioEventRTS *event ) const
{
	const AudioPriority priority = event->getAudioEventInfo()->m_priority;
	const MiniAudioType type = getSoundType(event);
	for (MiniPlayingAudioList::const_iterator it = m_playingAudio.begin(); it != m_playingAudio.end(); ++it) {
		if ((*it)->m_type == type && (*it)->getInfo()->m_priority < priority) {
			return TRUE;
		}
	}
	return FALSE;
}

//-------------------------------------------------------------------------------------------------
/** Release the sound with the lowest priority of all below that of the event, the oldest if there
	* are several. */
//-------------------------------------------------------------------------------------------------
Bool MiniAudioManager::killLowestPrioritySound( AudioEventRTS *event )
{
	const MiniAudioType type = getSoundType(event);
	AudioPriority lowest = event->getAudioEventInfo()->m_priority;
	MiniPlayingAudio *found = NULL;
	for (MiniPlayingAudioList::iterator it = m_playingAudio.begin(); it != m_playingAudio.end(); ++it) {
		if ((*it)->m_type == type && (*it)->getInfo()->m_priority < lowest) {
			found = *it;
			lowest = found->getInfo()->m_priority;
		}
	}

	if (!found) {
		return FALSE;
	}
	m_playingAudio.remove(found);
	releasePlayingAudio(found);
	return TRUE;
}

//-------------------------------------------------------------------------------------------------
void MiniAudioManager::adjustVolumeOfPlayingAudio( AsciiString eventName, Real newVolume )
{
	for (MiniPlayingAudioList::iterator it = m_playingAudio.begin(); it != m_playingAudio.end(); ++it) {
		if ((*it)->m_event->getEventName() == eventName) {
			(*it)->m_event->setVolume(newVolume);
			adjustPlayingVolume(*it);
		}
	}
}

//-------------------------------------------------------------------------------------------------
void MiniAudioManager::removePlayingAudio( AsciiString eventName )
{
	for (MiniPlayingAudioList::iterator it = m_playingAudio.begin(); it != m_playingAudio.end(); /* empty */) {
		MiniPlayingAudio *playing = *it;
		if (playing->m_event->getEventName() == eventName) {
			it = m_playingAudio.erase(it);
			releasePlayingAudio(playing);
		} else {
			++it;
		}
	}
}

//-------------------------------------------------------------------------------------------------
void MiniAudioManager::removeAllDisabledAudio( void )
{
	for (MiniPlayingAudioList::iterator it = m_playingAudio.begin(); it != m_playingAudio.end(); /* empty */) {
		MiniPlayingAudio *playing = *it;
		if (playing->m_event->getVolume() == 0.0f) {
			it = m_playingAudio.erase(it);
			releasePlayingAudio(playing);
		} else {
			++it;
		}
	}
}

#ifdef RTS_GAME_ZEROHOUR
//-------------------------------------------------------------------------------------------------
/** GameAudio keeps the 3D volume as it is while this is TRUE, which was the way around a hang of
	* Miles. MiniAudio needs no such thing. */
//-------------------------------------------------------------------------------------------------
Bool MiniAudioManager::has3DSensitiveStreamsPlaying( void ) const
{
	return FALSE;
}
#endif

//-------------------------------------------------------------------------------------------------
void MiniAudioManager::deleteRequest( AudioRequest *req )
{
	if (req->m_usePendingEvent) {
		releaseAudioEventRTS(req->m_pendingEvent);
	}
	req->deleteInstance();
}

//-------------------------------------------------------------------------------------------------
void MiniAudioManager::processRequestList( void )
{
	std::list<AudioRequest *>::iterator it;
	for (it = m_audioRequests.begin(); it != m_audioRequests.end(); /* empty */) {
		AudioRequest *req = *it;
		if (!shouldProcessRequestThisFrame(req)) {
			adjustRequest(req);
			++it;
			continue;
		}

		it = m_audioRequests.erase(it);
		if (!req->m_requiresCheckForSample || checkForSample(req)) {
			if (req->m_request == AR_Play) {
				playAudioEvent(req->m_pendingEvent);
				req->m_usePendingEvent = FALSE;		// the event is handed on
			} else if (req->m_request == AR_Stop) {
				stopAudioEvent(req->m_handleToInteractOn);
			}
		}
		deleteRequest(req);
	}
}

//-------------------------------------------------------------------------------------------------
Bool MiniAudioManager::shouldProcessRequestThisFrame( AudioRequest *req ) const
{
	return !req->m_usePendingEvent || req->m_pendingEvent->getDelay() < MSEC_PER_LOGICFRAME_REAL;
}

//-------------------------------------------------------------------------------------------------
void MiniAudioManager::adjustRequest( AudioRequest *req )
{
	if (req->m_usePendingEvent) {
		req->m_pendingEvent->decrementDelay(MSEC_PER_LOGICFRAME_REAL);
		req->m_requiresCheckForSample = true;
	}
}

//-------------------------------------------------------------------------------------------------
Bool MiniAudioManager::checkForSample( AudioRequest *req )
{
	if (!req->m_usePendingEvent) {
		return TRUE;
	}

	if (req->m_pendingEvent->getAudioEventInfo() == NULL) {
		getInfoForAudioEvent(req->m_pendingEvent);
		if (req->m_pendingEvent->getAudioEventInfo() == NULL) {
			return FALSE;
		}
	}

	// MilesAudioManager compares the wrong member here (m_type instead of m_soundType), so that it
	// hardly ever checks. Kept, as delayed sounds would play less often otherwise.
	if (req->m_pendingEvent->getAudioEventInfo()->m_type != AT_SoundEffect) {
		return TRUE;
	}
	return m_sound->canPlayNow(req->m_pendingEvent);
}

//-------------------------------------------------------------------------------------------------
void MiniAudioManager::processPlayingList( void )
{
	for (MiniPlayingAudioList::iterator it = m_playingAudio.begin(); it != m_playingAudio.end(); /* empty */) {
		MiniPlayingAudio *playing = *it;
		Bool release = FALSE;

		if (!playing->m_stopped && playing->hasSound()) {
			if (ma_sound_at_end(&playing->m_sound)) {
				portionCompleted(playing);
			} else if (playing->isMusic()) {
				ma_uint64 cursor = 0;
				ma_sound_get_cursor_in_pcm_frames(&playing->m_sound, &cursor);
				if (cursor < playing->m_lastCursor) {
					++playing->m_completedLoops;
				}
				playing->m_lastCursor = cursor;
			}
		}

		if (playing->m_stopped) {
			release = TRUE;
		} else if (playing->m_type == MAT_3D) {
			const Coord3D *pos = playing->m_event->getCurrentPosition();
			if (!pos) {
				release = TRUE;
			} else if (playing->m_event->isDead()) {
				// Its owner is gone: no further loops.
				playing->m_requestStop = TRUE;
				if (playing->hasSound()) {
					ma_sound_set_looping(&playing->m_sound, MA_FALSE);
				}
			} else {
				Real volume = getEffectiveVolume(playing->m_event);
				if (m_sound3DVolume > 0.0f && m_soundVolume > 0.0f) {
					volume /= m_soundVolume;
				}
				const AudioEventInfo *info = playing->getInfo();
				const Bool playAnyways = BitCheck(info->m_type, ST_GLOBAL) || info->m_priority == AP_CRITICAL;
				if (volume < getAudioSettings()->m_minVolume && !playAnyways) {
					release = TRUE;		// too far away
				} else if (playing->hasSound()) {
					ma_sound_set_position(&playing->m_sound, pos->x, pos->y, pos->z);
				}
			}
		}

		if (release) {
			it = m_playingAudio.erase(it);
			releasePlayingAudio(playing);
			continue;
		}

		++it;
	}

	for (MiniPlayingAudioList::iterator fit = m_forcePlayedAudio.begin(); fit != m_forcePlayedAudio.end(); /* empty */) {
		MiniPlayingAudio *playing = *fit;
		if (ma_sound_at_end(&playing->m_sound)) {
			fit = m_forcePlayedAudio.erase(fit);
			releasePlayingAudio(playing);
		} else {
			++fit;
		}
	}
}

//-------------------------------------------------------------------------------------------------
void MiniAudioManager::processFadingList( void )
{
	const Int fadeFrames = getAudioSettings()->m_fadeAudioFrames;
	for (MiniPlayingAudioList::iterator it = m_fadingAudio.begin(); it != m_fadingAudio.end(); /* empty */) {
		MiniPlayingAudio *playing = *it;
		if (playing->m_framesFaded >= fadeFrames || !playing->hasSound()) {
			it = m_fadingAudio.erase(it);
			releasePlayingAudio(playing);
			continue;
		}

		++playing->m_framesFaded;
		const Real fade = 1.0f - INT_TO_REAL(playing->m_framesFaded) / fadeFrames;
		ma_sound_set_volume(&playing->m_sound, clampVolume(playing->m_event->getVolume() * playing->m_event->getVolumeShift() * fade));
		++it;
	}
}

//-------------------------------------------------------------------------------------------------
void MiniAudioManager::setDeviceListenerPosition( void )
{
	if (!m_engine) {
		return;
	}

	ma_engine_listener_set_position(m_engine, 0, m_listenerPosition.x, m_listenerPosition.y, m_listenerPosition.z);
	if (m_listenerOrientation.length() > 0.0f) {
		ma_engine_listener_set_direction(m_engine, 0, m_listenerOrientation.x, m_listenerOrientation.y, m_listenerOrientation.z);
	}
}

//-------------------------------------------------------------------------------------------------
void *MiniAudioManager::getHandleForBink( void )
{
	if (!m_videoStream && m_engine) {
		m_videoStream = NEW MiniAudioStream(m_engine, &m_groups[MAG_SPEECH]);
	}
	return m_videoStream;
}

//-------------------------------------------------------------------------------------------------
void MiniAudioManager::releaseHandleForBink( void )
{
	delete m_videoStream;
	m_videoStream = NULL;
}

//-------------------------------------------------------------------------------------------------
void MiniAudioManager::friend_forcePlayAudioEventRTS( const AudioEventRTS *eventToPlay )
{
	if (!eventToPlay->getAudioEventInfo()) {
		getInfoForAudioEvent(eventToPlay);
		if (!eventToPlay->getAudioEventInfo()) {
			DEBUG_CRASH(("No info for forced audio event '%s'\n", eventToPlay->getEventName().str()));
			return;
		}
	}

	switch (eventToPlay->getAudioEventInfo()->m_soundType) {
		case AT_Music:
			if (!isOn(AudioAffect_Music))
				return;
			break;
		case AT_SoundEffect:
			if (!isOn(AudioAffect_Sound) || !isOn(AudioAffect_Sound3D))
				return;
			break;
		case AT_Streaming:
			if (!isOn(AudioAffect_Speech))
				return;
			break;
	}

	AudioEventRTS *event = NEW AudioEventRTS(*eventToPlay);
	event->generateFilename();
	event->generatePlayInfo();

	std::list<std::pair<AsciiString, Real> >::iterator it;
	for (it = m_adjustedVolumes.begin(); it != m_adjustedVolumes.end(); ++it) {
		if (it->first == event->getEventName()) {
			event->setVolume(it->second);
			break;
		}
	}

	// Even though the event type is not Speech, this is used only for mission briefings, so use the
	// speech slider to adjust the volume.
	MiniPlayingAudio *playing = NEW MiniPlayingAudio(event, MAT_STREAM);
	playing->m_group = MAG_SPEECH;
	if (!startPortion(playing)) {
		releasePlayingAudio(playing);
		return;
	}
	ma_sound_set_volume(&playing->m_sound, clampVolume(event->getVolume()));
	m_forcePlayedAudio.push_back(playing);
}

//-------------------------------------------------------------------------------------------------
void MiniAudioManager::setPreferredProvider( AsciiString provider )
{
}

//-------------------------------------------------------------------------------------------------
void MiniAudioManager::setPreferredSpeaker( AsciiString speakerType )
{
	m_preferredSpeaker = speakerType;
}

//-------------------------------------------------------------------------------------------------
Real MiniAudioManager::getFileLengthMS( AsciiString strToLoad ) const
{
	if (strToLoad.isEmpty()) {
		return 0.0f;
	}

	Real length = 0.0f;
	ma_decoder decoder;
	if (ma_decoder_init_vfs(getMiniAudioFileSystem(), strToLoad.str(), NULL, &decoder) == MA_SUCCESS) {
		ma_uint64 frames = 0;
		if (ma_decoder_get_length_in_pcm_frames(&decoder, &frames) == MA_SUCCESS) {
			length = INT_TO_REAL((Int)(frames * 1000 / decoder.outputSampleRate));
		}
		ma_decoder_uninit(&decoder);
	}
	return length;
}

//-------------------------------------------------------------------------------------------------
/** For the file cache of MilesAudioManager. MiniAudio keeps the files that play. */
//-------------------------------------------------------------------------------------------------
void MiniAudioManager::closeAnySamplesUsingFile( const void *fileToClose )
{
}

//-------------------------------------------------------------------------------------------------
/** Have the resource manager load a sound file, and keep it in memory after the sound. Returns
	* FALSE if there is no such file. */
//-------------------------------------------------------------------------------------------------
Bool MiniAudioManager::cacheFile( const AsciiString &name )
{
	for (std::list<MiniAudioFile>::iterator it = m_files.begin(); it != m_files.end(); ++it) {
		if (it->m_name == name) {
			m_files.splice(m_files.begin(), m_files, it);
			return TRUE;
		}
	}

	FileInfo info;
	if (!TheFileSystem->getFileInfo(name, &info)
			|| ma_resource_manager_register_file(ma_engine_get_resource_manager(m_engine), name.str(), 0) != MA_SUCCESS) {
		DEBUG_LOG(("Missing Audio File: '%s'\n", name.str()));
		return FALSE;
	}

	MiniAudioFile file;
	file.m_name = name;
	file.m_size = info.sizeLow;
	m_files.push_front(file);
	m_filesSize += file.m_size;
	freeCachedFiles(getAudioSettings()->m_maxCacheSize);
	return TRUE;
}

//-------------------------------------------------------------------------------------------------
/** Forget files, the longest unused first, until the rest is not larger than maxSize. The resource
	* manager keeps those that play until their sounds are gone. */
//-------------------------------------------------------------------------------------------------
void MiniAudioManager::freeCachedFiles( UnsignedInt maxSize )
{
	while (m_filesSize > maxSize && !m_files.empty()) {
		ma_resource_manager_unregister_file(ma_engine_get_resource_manager(m_engine), m_files.back().m_name.str());
		m_filesSize -= m_files.back().m_size;
		m_files.pop_back();
	}
}
