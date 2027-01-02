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

// FILE: DominateEnemySpecialPower.cpp ////////////////////////////////////////////////////////////
// Desc:   Takes over enemy units
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "DominateEnemySpecialPower.h"

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
DominateEnemySpecialPowerModuleData::DominateEnemySpecialPowerModuleData()
{
	m_dominateRadius = 0.0f;
	m_triggerFX = NULL;
	m_dominatedFX = NULL;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void DominateEnemySpecialPowerModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	SpecialAbilityUpdateModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "DominateRadius", INI::parseReal, NULL, offsetof( DominateEnemySpecialPowerModuleData, m_dominateRadius ) },
		{ "TriggerFX", INI::parseFXList, NULL, offsetof( DominateEnemySpecialPowerModuleData, m_triggerFX ) },
		{ "DominatedFX", INI::parseFXList, NULL, offsetof( DominateEnemySpecialPowerModuleData, m_dominatedFX ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
DominateEnemySpecialPower::DominateEnemySpecialPower( Thing *thing, const ModuleData* moduleData ) :
	SpecialAbilityUpdate( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
DominateEnemySpecialPower::~DominateEnemySpecialPower( void )
{
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void DominateEnemySpecialPower::crc( Xfer *xfer )
{
	SpecialAbilityUpdate::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void DominateEnemySpecialPower::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	SpecialAbilityUpdate::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void DominateEnemySpecialPower::loadPostProcess( void )
{
	SpecialAbilityUpdate::loadPostProcess();
}
