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

// FILE: ArrowStormUpdate.cpp /////////////////////////////////////////////////////////////////////
// Desc:   Fires many shots at the targets in an area
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "ArrowStormUpdate.h"

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
ArrowStormUpdateModuleData::ArrowStormUpdateModuleData()
{
	m_targetRadius = 0.0f;
	m_shotsPerTarget = 1;
	m_shotsPerBurst = 1;
	m_maxShots = 1;
	m_canShootEmptyGround = FALSE;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void ArrowStormUpdateModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	SpecialAbilityUpdateModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "WeaponTemplate", INI::parseAsciiString, NULL, offsetof( ArrowStormUpdateModuleData, m_weaponTemplateName ) },
		{ "TargetRadius", INI::parseReal, NULL, offsetof( ArrowStormUpdateModuleData, m_targetRadius ) },
		{ "ShotsPerTarget", INI::parseInt, NULL, offsetof( ArrowStormUpdateModuleData, m_shotsPerTarget ) },
		{ "ShotsPerBurst", INI::parseInt, NULL, offsetof( ArrowStormUpdateModuleData, m_shotsPerBurst ) },
		{ "MaxShots", INI::parseInt, NULL, offsetof( ArrowStormUpdateModuleData, m_maxShots ) },
		{ "CanShootEmptyGround", INI::parseBool, NULL, offsetof( ArrowStormUpdateModuleData, m_canShootEmptyGround ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
ArrowStormUpdate::ArrowStormUpdate( Thing *thing, const ModuleData* moduleData ) :
	SpecialAbilityUpdate( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
ArrowStormUpdate::~ArrowStormUpdate( void )
{
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void ArrowStormUpdate::crc( Xfer *xfer )
{
	SpecialAbilityUpdate::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void ArrowStormUpdate::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	SpecialAbilityUpdate::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void ArrowStormUpdate::loadPostProcess( void )
{
	SpecialAbilityUpdate::loadPostProcess();
}
