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

// FILE: RousingSpeechUpdate.cpp //////////////////////////////////////////////////////////////////
// Desc:   Encourages the units around a hero with a speech
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "RousingSpeechUpdate.h"

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
RousingSpeechUpdateModuleData::RousingSpeechUpdateModuleData()
{
	m_bonusRadius = 0.0f;
	m_speechDuration = 0;
	m_updateInterval = 0;
	m_leaderFX = NULL;
	m_followerFX = NULL;
	m_createWave = FALSE;
	m_waveWidth = 0.0f;
	m_levelUp = FALSE;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void RousingSpeechUpdateModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	SpecialAbilityUpdateModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "BonusRadius", INI::parseReal, NULL, offsetof( RousingSpeechUpdateModuleData, m_bonusRadius ) },
		{ "SpeechDuration", INI::parseDurationUnsignedInt, NULL, offsetof( RousingSpeechUpdateModuleData, m_speechDuration ) },
		{ "UpdateInterval", INI::parseDurationUnsignedInt, NULL, offsetof( RousingSpeechUpdateModuleData, m_updateInterval ) },
		{ "LeaderFX", INI::parseFXList, NULL, offsetof( RousingSpeechUpdateModuleData, m_leaderFX ) },
		{ "FollowerFX", INI::parseFXList, NULL, offsetof( RousingSpeechUpdateModuleData, m_followerFX ) },
		{ "CreateWave", INI::parseBool, NULL, offsetof( RousingSpeechUpdateModuleData, m_createWave ) },
		{ "WaveWidth", INI::parseReal, NULL, offsetof( RousingSpeechUpdateModuleData, m_waveWidth ) },
		{ "ModifierName", INI::parseAsciiStringVectorAppend, NULL, offsetof( RousingSpeechUpdateModuleData, m_modifierNames ) },
		{ "LevelUp", INI::parseBool, NULL, offsetof( RousingSpeechUpdateModuleData, m_levelUp ) },
		{ "ObjectFilter", INI::parseAsciiStringVector, NULL, offsetof( RousingSpeechUpdateModuleData, m_objectFilter ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
RousingSpeechUpdate::RousingSpeechUpdate( Thing *thing, const ModuleData* moduleData ) :
	SpecialAbilityUpdate( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
RousingSpeechUpdate::~RousingSpeechUpdate( void )
{
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void RousingSpeechUpdate::crc( Xfer *xfer )
{
	SpecialAbilityUpdate::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void RousingSpeechUpdate::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	SpecialAbilityUpdate::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void RousingSpeechUpdate::loadPostProcess( void )
{
	SpecialAbilityUpdate::loadPostProcess();
}
