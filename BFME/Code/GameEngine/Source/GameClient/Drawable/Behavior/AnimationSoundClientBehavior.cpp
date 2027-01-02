/*
**	The Battle for Middle-earth(tm)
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

// FILE: AnimationSoundClientBehavior.cpp /////////////////////////////////////////////////////////
// Desc:   Plays sounds at certain frames of the animations of an object, such as footsteps
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include <float.h>
#include "Common/GameAudio.h"
#include "AnimationSoundClientBehavior.h"

//-------------------------------------------------------------------------------------------------
/** Read model conditions up to the next keyword or the end of the line, and return that keyword */
//-------------------------------------------------------------------------------------------------
static const char *parseConditionsOfSound( INI *ini, ModelConditionFlags& conditions )
{
	const char *token = ini->getNextToken( ini->getSepsColon() );
	do
	{
		Int condition = ModelConditionFlags::getSingleBitFromName( token );
		if( condition < 0 )
		{
			DEBUG_CRASH(( "[LINE: %d - FILE: '%s'] AnimationSound: unknown model condition '%s'\n", ini->getLineNum(), ini->getFilename().str(), token ));
			throw INI_INVALID_DATA;
		}
		conditions.set( condition );
		token = ini->getNextTokenOrNull( ini->getSepsColon() );
	}
	while( token != NULL && stricmp( token, "ExcludedMC" ) != 0 && stricmp( token, "Animation" ) != 0 && stricmp( token, "Frames" ) != 0 );
	return token;
}

//-------------------------------------------------------------------------------------------------
/** Sound:<name> [RequiredMC:<conditions>] [ExcludedMC:<conditions>] Animation:<name> Frames:<numbers> ...
	* The last two can occur several times. */
//-------------------------------------------------------------------------------------------------
void AnimationSoundClientBehaviorModuleData::parseAnimationSound( INI *ini, void *instance, void * /*store*/, const void * /*userData*/ )
{
	AnimationSoundClientBehaviorModuleData *self = (AnimationSoundClientBehaviorModuleData *)instance;

	AnimationSound sound;
	sound.soundName = ini->getNextSubToken( "Sound" );
	if( TheAudio->findAudioEventInfo( sound.soundName ) == NULL )
	{
		DEBUG_CRASH(( "[LINE: %d - FILE: '%s'] AnimationSound: unknown sound '%s'\n", ini->getLineNum(), ini->getFilename().str(), sound.soundName.str() ));
		throw INI_INVALID_DATA;
	}

	const char *token = ini->getNextTokenOrNull( ini->getSepsColon() );
	if( token != NULL && stricmp( token, "RequiredMC" ) == 0 )
		token = parseConditionsOfSound( ini, sound.requiredConditions );
	if( token != NULL && stricmp( token, "ExcludedMC" ) == 0 )
		token = parseConditionsOfSound( ini, sound.excludedConditions );

	do
	{
		if( token == NULL || stricmp( token, "Animation" ) != 0 )
		{
			DEBUG_CRASH(( "[LINE: %d - FILE: '%s'] AnimationSound: expected 'Animation', got '%s'\n", ini->getLineNum(), ini->getFilename().str(), token ? token : "the end of the line" ));
			throw INI_INVALID_DATA;
		}
		sound.animationName = ini->getNextToken( ini->getSepsColon() );

		token = ini->getNextSubToken( "Frames" );
		do
		{
			sound.frame = INI::scanReal( token );
			self->m_animationSounds.push_back( sound );
			token = ini->getNextTokenOrNull( ini->getSepsColon() );
		}
		while( token != NULL && stricmp( token, "Animation" ) != 0 );
	}
	while( token != NULL );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
AnimationSoundClientBehaviorModuleData::AnimationSoundClientBehaviorModuleData()
{
	m_maxUpdateRangeCap = FLT_MAX;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void AnimationSoundClientBehaviorModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	ModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "AnimationSound", parseAnimationSound, NULL, 0 },
		{ "MaxUpdateRangeCap", INI::parsePositiveNonZeroReal, NULL, offsetof( AnimationSoundClientBehaviorModuleData, m_maxUpdateRangeCap ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
AnimationSoundClientBehavior::AnimationSoundClientBehavior( Thing *thing, const ModuleData* moduleData ) :
	DrawableModule( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
AnimationSoundClientBehavior::~AnimationSoundClientBehavior( void )
{
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void AnimationSoundClientBehavior::crc( Xfer *xfer )
{
	DrawableModule::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void AnimationSoundClientBehavior::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	DrawableModule::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void AnimationSoundClientBehavior::loadPostProcess( void )
{
	DrawableModule::loadPostProcess();
}
