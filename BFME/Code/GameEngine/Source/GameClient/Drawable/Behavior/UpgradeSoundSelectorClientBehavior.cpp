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

// FILE: UpgradeSoundSelectorClientBehavior.cpp ///////////////////////////////////////////////////
// Desc:   Other voices and sounds for an object with certain upgrades
//         The name of the module comes from the original, that of this file is guessed.
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "UpgradeSoundSelectorClientBehavior.h"

//-------------------------------------------------------------------------------------------------
/** VoicePriority */
//-------------------------------------------------------------------------------------------------
static void parseVoicePriority( INI *ini, void *instance, void *store, const void *userData )
{
	((SoundUpgrade *)instance)->m_hasVoicePriority = TRUE;
	INI::parseInt( ini, instance, store, userData );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void UpgradeSoundSelectorClientBehaviorModuleData::parseSoundUpgrade( INI *ini, void *instance, void * /*store*/, const void * /*userData*/ )
{
	static const FieldParse myFieldParse[] =
	{
		{ "UnitSpecificSounds", ThingTemplate::parsePerUnitSounds, NULL, offsetof( SoundUpgrade, m_perUnitSounds ) },
		{ "VoicePriority", parseVoicePriority, NULL, offsetof( SoundUpgrade, m_voicePriority ) },
		{ "ExcludedUpgrades", INI::parseAsciiStringVectorAppend, NULL, offsetof( SoundUpgrade, m_excludedUpgradeNames ) },
		{ 0, 0, 0, 0 }
	};
	MultiIniFieldParse p;
	p.add( myFieldParse );
	p.add( ThingTemplate::getAudioFieldParse(), offsetof( SoundUpgrade, m_audio ) );

	SoundUpgrade upgrade;
	for( const char *token = ini->getNextTokenOrNull(); token != NULL; token = ini->getNextTokenOrNull() )
		upgrade.m_requiredUpgradeNames.push_back( AsciiString( token ) );
	ini->initFromINIMulti( &upgrade, p );
	((UpgradeSoundSelectorClientBehaviorModuleData *)instance)->m_soundUpgrades.push_back( upgrade );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
UpgradeSoundSelectorClientBehaviorModuleData::UpgradeSoundSelectorClientBehaviorModuleData()
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void UpgradeSoundSelectorClientBehaviorModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	ModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "SoundUpgrade", parseSoundUpgrade, NULL, 0 },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
UpgradeSoundSelectorClientBehavior::UpgradeSoundSelectorClientBehavior( Thing *thing, const ModuleData* moduleData ) :
	DrawableModule( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
UpgradeSoundSelectorClientBehavior::~UpgradeSoundSelectorClientBehavior( void )
{
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void UpgradeSoundSelectorClientBehavior::crc( Xfer *xfer )
{
	DrawableModule::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void UpgradeSoundSelectorClientBehavior::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	DrawableModule::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void UpgradeSoundSelectorClientBehavior::loadPostProcess( void )
{
	DrawableModule::loadPostProcess();
}
