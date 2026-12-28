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

// MiniAudioManager.h /////////////////////////////////////////////////////////
// The audio manager on top of MiniAudio (RTS_MINIAUDIO), for the platforms without Miles. Limits,
// priorities, loops and fading follow MilesAudioManager.
///////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef __MINIAUDIOMANAGER_H_
#define __MINIAUDIOMANAGER_H_

#include <list>

#include "Common/AsciiString.h"
#include "Common/GameAudio.h"

struct ma_engine;
struct ma_sound;
struct AudioRequest;
struct MiniPlayingAudio;
class MiniAudioStream;

typedef std::list<MiniPlayingAudio *> MiniPlayingAudioList;

/// A sound file that MiniAudio's resource manager keeps in memory.
struct MiniAudioFile
{
	AsciiString m_name;
	UnsignedInt m_size;
};

class MiniAudioManager : public AudioManager
{
public:

	MiniAudioManager();
	virtual ~MiniAudioManager();

#if defined(_DEBUG) || defined(_INTERNAL)
	virtual void audioDebugDisplay( DebugDisplayInterface *dd, void *userData, FILE *fp = NULL );
#endif

	// SubsystemInterface
	virtual void init( void );
	virtual void reset( void );
	virtual void update( void );

	virtual void stopAudio( AudioAffect which );
	virtual void pauseAudio( AudioAffect which );
	virtual void resumeAudio( AudioAffect which );
	virtual void pauseAmbient( Bool shouldPause );
#ifndef RTS_GAME_ZEROHOUR
	virtual void stopAllAmbientsBy( Object *obj );
	virtual void stopAllAmbientsBy( Drawable *draw );
#endif

	virtual void killAudioEventImmediately( AudioHandle audioEvent );

	virtual void nextMusicTrack( void );
	virtual void prevMusicTrack( void );
	virtual Bool isMusicPlaying( void ) const;
	virtual Bool hasMusicTrackCompleted( const AsciiString& trackName, Int numberOfTimes ) const;
	virtual AsciiString getMusicTrackName( void ) const;

	virtual Bool isCurrentlyPlaying( AudioHandle handle );

	virtual void openDevice( void );
	virtual void closeDevice( void );
	virtual void *getDevice( void );

	/// Nothing calls this: processPlayingList() looks for the sounds that came to their end.
	virtual void notifyOfAudioCompletion( UnsignedInt audioCompleted, UnsignedInt flags );

	// MiniAudio is the only provider.
	virtual UnsignedInt getProviderCount( void ) const;
	virtual AsciiString getProviderName( UnsignedInt providerNum ) const;
	virtual UnsignedInt getProviderIndex( AsciiString providerName ) const;
	virtual void selectProvider( UnsignedInt providerNdx );
	virtual void unselectProvider( void );
	virtual UnsignedInt getSelectedProvider( void ) const;
	virtual void setSpeakerType( UnsignedInt speakerType );
	virtual UnsignedInt getSpeakerType( void );

	virtual UnsignedInt getNum2DSamples( void ) const;
	virtual UnsignedInt getNum3DSamples( void ) const;
	virtual UnsignedInt getNumStreams( void ) const;

	virtual Bool doesViolateLimit( AudioEventRTS *event ) const;
	virtual Bool isPlayingLowerPriority( AudioEventRTS *event ) const;
	virtual Bool isPlayingAlready( AudioEventRTS *event ) const;
	virtual Bool isObjectPlayingVoice( UnsignedInt objID ) const;

	virtual void adjustVolumeOfPlayingAudio( AsciiString eventName, Real newVolume );
	virtual void removePlayingAudio( AsciiString eventName );
	virtual void removeAllDisabledAudio( void );

#ifdef RTS_GAME_ZEROHOUR
	virtual Bool has3DSensitiveStreamsPlaying( void ) const;
#endif

	virtual void *getHandleForBink( void );				///< the MiniAudioStream for the videos
	virtual void releaseHandleForBink( void );

	virtual void friend_forcePlayAudioEventRTS( const AudioEventRTS *eventToPlay );

	virtual void processRequestList( void );

	virtual void setPreferredProvider( AsciiString provider );
	virtual void setPreferredSpeaker( AsciiString speakerType );

	virtual Real getFileLengthMS( AsciiString strToLoad ) const;
	virtual void closeAnySamplesUsingFile( const void *fileToClose );

protected:

	virtual void setDeviceListenerPosition( void );

private:

	// requests
	void playAudioEvent( AudioEventRTS *event );
	void stopAudioEvent( AudioHandle handle );
	Bool shouldProcessRequestThisFrame( AudioRequest *req ) const;
	void adjustRequest( AudioRequest *req );
	Bool checkForSample( AudioRequest *req );
	void deleteRequest( AudioRequest *req );			///< with the event it did not hand on

	// playing audio
	Bool startPortion( MiniPlayingAudio *playing );	///< play the portion of the event that is next
	void stopPortion( MiniPlayingAudio *playing );
	Bool startNextLoop( MiniPlayingAudio *playing );
	void portionCompleted( MiniPlayingAudio *playing );
	void releasePlayingAudio( MiniPlayingAudio *playing );
	Bool releaseHandle( MiniPlayingAudioList &list, AudioHandle handle, Int type );
	void stopAllAudioImmediately( void );
	void stopAllSpeech( void );
	Bool killLowestPrioritySound( AudioEventRTS *event );
	void processPlayingList( void );
	void processFadingList( void );

	Int countPlaying( Int type ) const;
	MiniPlayingAudio *findMusic( void ) const;
	void adjustGroupVolumes( void );								///< to the volumes of the options and the scripts
	void adjustPlayingVolume( MiniPlayingAudio *playing );	///< to that of the event
	Real getEffectiveVolume( AudioEventRTS *event ) const;	///< with the distance from the listener

	// files
	Bool cacheFile( const AsciiString &name );
	void freeCachedFiles( UnsignedInt maxSize );

	ma_engine *m_engine;														///< NULL without an audio device
	ma_sound *m_groups;															///< ma_sound_groups, one for each volume (MiniAudioGroup)
	MiniAudioStream *m_videoStream;

	MiniPlayingAudioList m_playingAudio;						///< the oldest first
	MiniPlayingAudioList m_fadingAudio;							///< music on its way out
	MiniPlayingAudioList m_forcePlayedAudio;				///< of friend_forcePlayAudioEventRTS()

	std::list<MiniAudioFile> m_files;								///< the last used first
	UnsignedInt m_filesSize;

	UnsignedInt m_selectedSpeakerType;
	AsciiString m_preferredSpeaker;
};

#endif // __MINIAUDIOMANAGER_H_
