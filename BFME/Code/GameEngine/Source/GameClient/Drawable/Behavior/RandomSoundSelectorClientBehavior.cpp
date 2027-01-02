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

// FILE: RandomSoundSelectorClientBehavior.cpp ////////////////////////////////////////////////////
// Desc:   Other voices and sounds by chance, such as for a mixed group of peasants
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "RandomSoundSelectorClientBehavior.h"

//-------------------------------------------------------------------------------------------------
/** VoicePriority */
//-------------------------------------------------------------------------------------------------
static void parseVoicePriority( INI *ini, void *instance, void *store, const void *userData )
{
	((RandomSoundSelectorClientBehaviorModuleData *)instance)->m_hasVoicePriority = TRUE;
	INI::parseInt( ini, instance, store, userData );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
RandomSoundSelectorClientBehaviorModuleData::RandomSoundSelectorClientBehaviorModuleData()
{
	m_chance = 0.5f;
	m_rerollOnEveryFrame = TRUE;
	m_voicePriority = 0;
	m_hasVoicePriority = FALSE;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void RandomSoundSelectorClientBehaviorModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	ModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "Chance", INI::parsePercentToReal, NULL, offsetof( RandomSoundSelectorClientBehaviorModuleData, m_chance ) },
		{ "RerollOnEveryFrame", INI::parseBool, NULL, offsetof( RandomSoundSelectorClientBehaviorModuleData, m_rerollOnEveryFrame ) },
		{ "UnitSpecificSounds", ThingTemplate::parsePerUnitSounds, NULL, offsetof( RandomSoundSelectorClientBehaviorModuleData, m_perUnitSounds ) },
		{ "VoicePriority", parseVoicePriority, NULL, offsetof( RandomSoundSelectorClientBehaviorModuleData, m_voicePriority ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
	p.add( ThingTemplate::getAudioFieldParse(), offsetof( RandomSoundSelectorClientBehaviorModuleData, m_audio ) );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
RandomSoundSelectorClientBehavior::RandomSoundSelectorClientBehavior( Thing *thing, const ModuleData* moduleData ) :
	DrawableModule( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
RandomSoundSelectorClientBehavior::~RandomSoundSelectorClientBehavior( void )
{
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void RandomSoundSelectorClientBehavior::crc( Xfer *xfer )
{
	DrawableModule::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void RandomSoundSelectorClientBehavior::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	DrawableModule::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void RandomSoundSelectorClientBehavior::loadPostProcess( void )
{
	DrawableModule::loadPostProcess();
}
