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

// FILE: WeaponModeSpecialPowerUpdate.cpp /////////////////////////////////////////////////////////
// Desc:   Gives an object another weapon and a modifier for some time
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#define DEFINE_WEAPONSLOTTYPE_NAMES
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "WeaponModeSpecialPowerUpdate.h"

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
WeaponModeSpecialPowerUpdateModuleData::WeaponModeSpecialPowerUpdateModuleData()
{
	m_duration = 0;
	m_lockWeaponSlot = WEAPONSLOT_COUNT;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void WeaponModeSpecialPowerUpdateModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	SpecialPowerUpdateModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "Duration", INI::parseDurationUnsignedInt, NULL, offsetof( WeaponModeSpecialPowerUpdateModuleData, m_duration ) },
		{ "AttributeModifier", INI::parseAsciiString, NULL, offsetof( WeaponModeSpecialPowerUpdateModuleData, m_attributeModifier ) },
		{ "WeaponSetFlags", WeaponSetFlags::parseFromINI, NULL, offsetof( WeaponModeSpecialPowerUpdateModuleData, m_weaponSetFlags ) },
		{ "LockWeaponSlot", INI::parseLookupList, TheWeaponSlotTypeNamesLookupList, offsetof( WeaponModeSpecialPowerUpdateModuleData, m_lockWeaponSlot ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
WeaponModeSpecialPowerUpdate::WeaponModeSpecialPowerUpdate( Thing *thing, const ModuleData* moduleData ) :
	UpdateModule( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
WeaponModeSpecialPowerUpdate::~WeaponModeSpecialPowerUpdate( void )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
UpdateSleepTime WeaponModeSpecialPowerUpdate::update()
{
	return UPDATE_SLEEP_FOREVER;
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void WeaponModeSpecialPowerUpdate::crc( Xfer *xfer )
{
	UpdateModule::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void WeaponModeSpecialPowerUpdate::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	UpdateModule::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void WeaponModeSpecialPowerUpdate::loadPostProcess( void )
{
	UpdateModule::loadPostProcess();
}
