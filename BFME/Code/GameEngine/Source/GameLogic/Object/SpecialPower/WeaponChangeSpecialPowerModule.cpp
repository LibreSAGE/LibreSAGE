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

// FILE: WeaponChangeSpecialPowerModule.cpp ///////////////////////////////////////////////////////
// Desc:   Switches a set of weapons on and off
//         The name of the module comes from the original, that of this file is guessed.
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "WeaponChangeSpecialPowerModule.h"

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
WeaponChangeSpecialPowerModuleModuleData::WeaponChangeSpecialPowerModuleModuleData()
{
	m_toggleOnSleepFrames = 0;
	m_toggleOffSleepFrames = 0;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void WeaponChangeSpecialPowerModuleModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	SpecialPowerModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "FlagsUsedForToggle", WeaponSetFlags::parseFromINI, NULL, offsetof( WeaponChangeSpecialPowerModuleModuleData, m_flagsUsedForToggle ) },
		{ "ToggleOnSleepFrames", INI::parseInt, NULL, offsetof( WeaponChangeSpecialPowerModuleModuleData, m_toggleOnSleepFrames ) },
		{ "ToggleOffSleepFrames", INI::parseInt, NULL, offsetof( WeaponChangeSpecialPowerModuleModuleData, m_toggleOffSleepFrames ) },
		{ "ToggleOnAttributeModifier", INI::parseAsciiString, NULL, offsetof( WeaponChangeSpecialPowerModuleModuleData, m_toggleOnAttributeModifier ) },
		{ "ToggleOffAttributeModifier", INI::parseAsciiString, NULL, offsetof( WeaponChangeSpecialPowerModuleModuleData, m_toggleOffAttributeModifier ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
WeaponChangeSpecialPowerModule::WeaponChangeSpecialPowerModule( Thing *thing, const ModuleData* moduleData ) :
	SpecialPowerModule( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
WeaponChangeSpecialPowerModule::~WeaponChangeSpecialPowerModule( void )
{
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void WeaponChangeSpecialPowerModule::crc( Xfer *xfer )
{
	SpecialPowerModule::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void WeaponChangeSpecialPowerModule::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	SpecialPowerModule::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void WeaponChangeSpecialPowerModule::loadPostProcess( void )
{
	SpecialPowerModule::loadPostProcess();
}
