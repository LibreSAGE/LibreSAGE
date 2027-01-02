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

// FILE: AimWeaponBehavior.cpp ////////////////////////////////////////////////////////////////////
// Desc:   Lets a unit aim up, down, near or far
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "AimWeaponBehavior.h"

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
AimWeaponBehaviorModuleData::AimWeaponBehaviorModuleData()
{
	m_aimLowThreshold = -0.05f;
	m_aimHighThreshold = 0.05f;
	m_aimNearDistance = 0.0f;
	m_aimFarDistance = FLT_MAX;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void AimWeaponBehaviorModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	UpdateModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "AimLowThreshold", INI::parseReal, NULL, offsetof( AimWeaponBehaviorModuleData, m_aimLowThreshold ) },
		{ "AimHighThreshold", INI::parseReal, NULL, offsetof( AimWeaponBehaviorModuleData, m_aimHighThreshold ) },
		{ "AimNearDistance", INI::parseReal, NULL, offsetof( AimWeaponBehaviorModuleData, m_aimNearDistance ) },
		{ "AimFarDistance", INI::parseReal, NULL, offsetof( AimWeaponBehaviorModuleData, m_aimFarDistance ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
AimWeaponBehavior::AimWeaponBehavior( Thing *thing, const ModuleData* moduleData ) :
	UpdateModule( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
AimWeaponBehavior::~AimWeaponBehavior( void )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
UpdateSleepTime AimWeaponBehavior::update()
{
	return UPDATE_SLEEP_FOREVER;
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void AimWeaponBehavior::crc( Xfer *xfer )
{
	UpdateModule::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void AimWeaponBehavior::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	UpdateModule::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void AimWeaponBehavior::loadPostProcess( void )
{
	UpdateModule::loadPostProcess();
}
