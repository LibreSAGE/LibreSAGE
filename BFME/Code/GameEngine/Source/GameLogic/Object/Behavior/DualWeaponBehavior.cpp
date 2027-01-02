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

// FILE: DualWeaponBehavior.cpp ///////////////////////////////////////////////////////////////////
// Desc:   Switches between the weapons for close and for long range
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "DualWeaponBehavior.h"

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
DualWeaponBehaviorModuleData::DualWeaponBehaviorModuleData()
{
	m_switchWeaponOnCloseRangeDistance = 0.0f;
	m_useCloseRangeWhileMounted = FALSE;
	m_minimumSwitchTime = 0;
	m_useHordeRangeWeapon = FALSE;
	m_useRealVictimRange = FALSE;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void DualWeaponBehaviorModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	UpdateModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "SwitchWeaponOnCloseRangeDistance", INI::parseReal, NULL, offsetof( DualWeaponBehaviorModuleData, m_switchWeaponOnCloseRangeDistance ) },
		{ "UseCloseRangeWhileMounted", INI::parseBool, NULL, offsetof( DualWeaponBehaviorModuleData, m_useCloseRangeWhileMounted ) },
		{ "MinimumSwitchTime", INI::parseDurationUnsignedInt, NULL, offsetof( DualWeaponBehaviorModuleData, m_minimumSwitchTime ) },
		{ "UseHordeRangeWeapon", INI::parseBool, NULL, offsetof( DualWeaponBehaviorModuleData, m_useHordeRangeWeapon ) },
		{ "UseRealVictimRange", INI::parseBool, NULL, offsetof( DualWeaponBehaviorModuleData, m_useRealVictimRange ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
DualWeaponBehavior::DualWeaponBehavior( Thing *thing, const ModuleData* moduleData ) :
	UpdateModule( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
DualWeaponBehavior::~DualWeaponBehavior( void )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
UpdateSleepTime DualWeaponBehavior::update()
{
	return UPDATE_SLEEP_FOREVER;
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void DualWeaponBehavior::crc( Xfer *xfer )
{
	UpdateModule::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void DualWeaponBehavior::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	UpdateModule::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void DualWeaponBehavior::loadPostProcess( void )
{
	UpdateModule::loadPostProcess();
}
