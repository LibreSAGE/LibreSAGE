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

// FILE: AODCrushCollide.cpp //////////////////////////////////////////////////////////////////////
// Desc:   The army of the dead hurts everything it runs through
//         The name of the module comes from the original, that of this file is guessed.
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#define DEFINE_DEATH_NAMES
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "AODCrushCollide.h"

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
AODCrushCollideModuleData::AODCrushCollideModuleData()
{
	m_smallFXList = NULL;
	m_smallObjectCreationList = NULL;
	m_mediumFXList = NULL;
	m_mediumObjectCreationList = NULL;
	m_largeFXList = NULL;
	m_largeObjectCreationList = NULL;
	m_damageType = DAMAGE_CRUSH;
	m_deathType = DEATH_NORMAL;
	m_damage = 0.0f;
	m_specialDamageType = DAMAGE_CRUSH;
	m_specialDeathType = DEATH_NORMAL;
	m_specialDamage = 0.0f;
	m_selfDamageType = DAMAGE_CRUSH;
	m_selfDeathType = DEATH_NORMAL;
	m_selfDamage = 0.0f;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void AODCrushCollideModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	CollideModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "SmallFXList", INI::parseFXList, NULL, offsetof( AODCrushCollideModuleData, m_smallFXList ) },
		{ "SmallObjectCreationList", INI::parseObjectCreationList, NULL, offsetof( AODCrushCollideModuleData, m_smallObjectCreationList ) },
		{ "MediumFXList", INI::parseFXList, NULL, offsetof( AODCrushCollideModuleData, m_mediumFXList ) },
		{ "MediumObjectCreationList", INI::parseObjectCreationList, NULL, offsetof( AODCrushCollideModuleData, m_mediumObjectCreationList ) },
		{ "LargeFXList", INI::parseFXList, NULL, offsetof( AODCrushCollideModuleData, m_largeFXList ) },
		{ "LargeObjectCreationList", INI::parseObjectCreationList, NULL, offsetof( AODCrushCollideModuleData, m_largeObjectCreationList ) },
		{ "Damage", INI::parseReal, NULL, offsetof( AODCrushCollideModuleData, m_damage ) },
		{ "DamageType", DamageTypeFlags::parseSingleBitFromINI, NULL, offsetof( AODCrushCollideModuleData, m_damageType ) },
		{ "DeathType", INI::parseIndexList, TheDeathNames, offsetof( AODCrushCollideModuleData, m_deathType ) },
		{ "SpecialDamage", INI::parseReal, NULL, offsetof( AODCrushCollideModuleData, m_specialDamage ) },
		{ "SpecialDamageType", DamageTypeFlags::parseSingleBitFromINI, NULL, offsetof( AODCrushCollideModuleData, m_specialDamageType ) },
		{ "SpecialDeathType", INI::parseIndexList, TheDeathNames, offsetof( AODCrushCollideModuleData, m_specialDeathType ) },
		{ "SelfDamage", INI::parseReal, NULL, offsetof( AODCrushCollideModuleData, m_selfDamage ) },
		{ "SelfDamageType", DamageTypeFlags::parseSingleBitFromINI, NULL, offsetof( AODCrushCollideModuleData, m_selfDamageType ) },
		{ "SelfDeathType", INI::parseIndexList, TheDeathNames, offsetof( AODCrushCollideModuleData, m_selfDeathType ) },
		{ "SpecialObject", INI::parseAsciiStringVector, NULL, offsetof( AODCrushCollideModuleData, m_specialObject ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
AODCrushCollide::AODCrushCollide( Thing *thing, const ModuleData* moduleData ) :
	CollideModule( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
AODCrushCollide::~AODCrushCollide( void )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void AODCrushCollide::onCollide( Object * /*other*/, const Coord3D * /*loc*/, const Coord3D * /*normal*/ )
{
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void AODCrushCollide::crc( Xfer *xfer )
{
	CollideModule::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void AODCrushCollide::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	CollideModule::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void AODCrushCollide::loadPostProcess( void )
{
	CollideModule::loadPostProcess();
}
