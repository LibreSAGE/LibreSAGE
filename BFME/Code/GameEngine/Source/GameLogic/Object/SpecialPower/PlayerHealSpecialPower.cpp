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

// FILE: PlayerHealSpecialPower.cpp ///////////////////////////////////////////////////////////////
// Desc:   Heals the units in an area
//         The name of the module comes from the original, that of this file is guessed.
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "PlayerHealSpecialPower.h"

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
PlayerHealSpecialPowerModuleData::PlayerHealSpecialPowerModuleData()
{
	m_healAmount = 0.0f;
	m_healRadius = 100.0f;
	m_healFX = NULL;
	m_healOCL = NULL;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void PlayerHealSpecialPowerModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	SpecialPowerModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "HealAmount", INI::parseReal, NULL, offsetof( PlayerHealSpecialPowerModuleData, m_healAmount ) },
		{ "HealAffects", KindOfMaskType::parseFromINI, NULL, offsetof( PlayerHealSpecialPowerModuleData, m_healAffects ) },
		{ "HealRadius", INI::parseReal, NULL, offsetof( PlayerHealSpecialPowerModuleData, m_healRadius ) },
		{ "HealFX", INI::parseFXList, NULL, offsetof( PlayerHealSpecialPowerModuleData, m_healFX ) },
		{ "HealOCL", INI::parseObjectCreationList, NULL, offsetof( PlayerHealSpecialPowerModuleData, m_healOCL ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
PlayerHealSpecialPower::PlayerHealSpecialPower( Thing *thing, const ModuleData* moduleData ) :
	SpecialPowerModule( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
PlayerHealSpecialPower::~PlayerHealSpecialPower( void )
{
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void PlayerHealSpecialPower::crc( Xfer *xfer )
{
	SpecialPowerModule::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void PlayerHealSpecialPower::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	SpecialPowerModule::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void PlayerHealSpecialPower::loadPostProcess( void )
{
	SpecialPowerModule::loadPostProcess();
}
