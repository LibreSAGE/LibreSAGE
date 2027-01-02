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

// FILE: ModelConditionSoundSelectorClientBehavior.cpp ////////////////////////////////////////////
// Desc:   Other voices and sounds while an object has certain model conditions, such as a hero on a horse
//         The name of the module comes from the original, that of this file is guessed.
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "ModelConditionSoundSelectorClientBehavior.h"

//-------------------------------------------------------------------------------------------------
/** VoicePriority */
//-------------------------------------------------------------------------------------------------
static void parseVoicePriority( INI *ini, void *instance, void *store, const void *userData )
{
	((SoundState *)instance)->m_hasVoicePriority = TRUE;
	INI::parseInt( ini, instance, store, userData );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void ModelConditionSoundSelectorClientBehaviorModuleData::parseSoundState( INI *ini, void *instance, void * /*store*/, const void * /*userData*/ )
{
	static const FieldParse myFieldParse[] =
	{
		{ "UnitSpecificSounds", ThingTemplate::parsePerUnitSounds, NULL, offsetof( SoundState, m_perUnitSounds ) },
		{ "VoicePriority", parseVoicePriority, NULL, offsetof( SoundState, m_voicePriority ) },
		{ 0, 0, 0, 0 }
	};
	MultiIniFieldParse p;
	p.add( myFieldParse );
	p.add( ThingTemplate::getAudioFieldParse(), offsetof( SoundState, m_audio ) );

	SoundState state;
	state.m_conditions.parse( ini, NULL );
	ini->initFromINIMulti( &state, p );
	((ModelConditionSoundSelectorClientBehaviorModuleData *)instance)->m_soundStates.push_back( state );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
ModelConditionSoundSelectorClientBehaviorModuleData::ModelConditionSoundSelectorClientBehaviorModuleData()
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void ModelConditionSoundSelectorClientBehaviorModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	ModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "SoundState", parseSoundState, NULL, 0 },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
ModelConditionSoundSelectorClientBehavior::ModelConditionSoundSelectorClientBehavior( Thing *thing, const ModuleData* moduleData ) :
	DrawableModule( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
ModelConditionSoundSelectorClientBehavior::~ModelConditionSoundSelectorClientBehavior( void )
{
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void ModelConditionSoundSelectorClientBehavior::crc( Xfer *xfer )
{
	DrawableModule::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void ModelConditionSoundSelectorClientBehavior::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	DrawableModule::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void ModelConditionSoundSelectorClientBehavior::loadPostProcess( void )
{
	DrawableModule::loadPostProcess();
}
