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

// FILE: LevelGrantSpecialPower.cpp ///////////////////////////////////////////////////////////////
// Desc:   Gives experience to the units around an object
//         The name of the module comes from the original, that of this file is guessed.
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "LevelGrantSpecialPower.h"

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
LevelGrantSpecialPowerModuleData::LevelGrantSpecialPowerModuleData()
{
	m_numberOfLevels = 1;
	m_experience = 0;
	m_radiusEffect = 0.0f;
	m_levelFX = NULL;
	m_useKindOf = FALSE;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void LevelGrantSpecialPowerModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	SpecialAbilityUpdateModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "NumberOfLevels", INI::parseInt, NULL, offsetof( LevelGrantSpecialPowerModuleData, m_numberOfLevels ) },
		{ "Experience", INI::parseInt, NULL, offsetof( LevelGrantSpecialPowerModuleData, m_experience ) },
		{ "RadiusEffect", INI::parseReal, NULL, offsetof( LevelGrantSpecialPowerModuleData, m_radiusEffect ) },
		{ "LevelFX", INI::parseFXList, NULL, offsetof( LevelGrantSpecialPowerModuleData, m_levelFX ) },
		{ "AcceptanceFilter", INI::parseAsciiStringVector, NULL, offsetof( LevelGrantSpecialPowerModuleData, m_acceptanceFilter ) },
		{ "AffectsKindOf", KindOfMaskType::parseFromINI, NULL, offsetof( LevelGrantSpecialPowerModuleData, m_affectsKindOf ) },
		{ "UseKindOf", INI::parseBool, NULL, offsetof( LevelGrantSpecialPowerModuleData, m_useKindOf ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
LevelGrantSpecialPower::LevelGrantSpecialPower( Thing *thing, const ModuleData* moduleData ) :
	SpecialAbilityUpdate( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
LevelGrantSpecialPower::~LevelGrantSpecialPower( void )
{
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void LevelGrantSpecialPower::crc( Xfer *xfer )
{
	SpecialAbilityUpdate::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void LevelGrantSpecialPower::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	SpecialAbilityUpdate::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void LevelGrantSpecialPower::loadPostProcess( void )
{
	SpecialAbilityUpdate::loadPostProcess();
}
