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

// FILE: AudioLoopUpgrade.cpp /////////////////////////////////////////////////////////////////////
// Desc:   Plays a sound in a loop, such as that of the construction of a wall upgrade
//         The name of the module comes from the original, that of this file is guessed.
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "AudioLoopUpgrade.h"

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
AudioLoopUpgradeModuleData::AudioLoopUpgradeModuleData()
{
	m_sound = NULL;
	m_killAfterFrames = 0;
	m_killOnDeath = TRUE;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void AudioLoopUpgradeModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	UpgradeModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "SoundToPlay", INI::parseDynamicAudioEventRTS, NULL, offsetof( AudioLoopUpgradeModuleData, m_sound ) },
		{ "KillAfterMS", INI::parseDurationUnsignedInt, NULL, offsetof( AudioLoopUpgradeModuleData, m_killAfterFrames ) },
		{ "KillOnDeath", INI::parseBool, NULL, offsetof( AudioLoopUpgradeModuleData, m_killOnDeath ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
	p.add( DieMuxData::getFieldParse(), offsetof( AudioLoopUpgradeModuleData, m_dieMuxData ) );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
AudioLoopUpgrade::AudioLoopUpgrade( Thing *thing, const ModuleData* moduleData ) :
	UpgradeModule( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
AudioLoopUpgrade::~AudioLoopUpgrade( void )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void AudioLoopUpgrade::upgradeImplementation( void )
{
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void AudioLoopUpgrade::crc( Xfer *xfer )
{
	UpgradeModule::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void AudioLoopUpgrade::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	UpgradeModule::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void AudioLoopUpgrade::loadPostProcess( void )
{
	UpgradeModule::loadPostProcess();
}
