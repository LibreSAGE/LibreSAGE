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

// FILE: WeaponSetSpecialAbilityUpdate.cpp ////////////////////////////////////////////////////////
// Desc:   Gives an object another set of weapons for some time
//         The name of the module comes from the original, that of this file is guessed.
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "WeaponSetSpecialAbilityUpdate.h"

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
WeaponSetSpecialAbilityUpdateModuleData::WeaponSetSpecialAbilityUpdateModuleData()
{
	m_weaponsetEffectDuration = 0;
	m_whichWeaponSet = 0;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void WeaponSetSpecialAbilityUpdateModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	SpecialAbilityUpdateModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "WeaponsetEffectDuration", INI::parseDurationUnsignedInt, NULL, offsetof( WeaponSetSpecialAbilityUpdateModuleData, m_weaponsetEffectDuration ) },
		{ "WhichWeaponSet", INI::parseInt, NULL, offsetof( WeaponSetSpecialAbilityUpdateModuleData, m_whichWeaponSet ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
WeaponSetSpecialAbilityUpdate::WeaponSetSpecialAbilityUpdate( Thing *thing, const ModuleData* moduleData ) :
	SpecialAbilityUpdate( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
WeaponSetSpecialAbilityUpdate::~WeaponSetSpecialAbilityUpdate( void )
{
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void WeaponSetSpecialAbilityUpdate::crc( Xfer *xfer )
{
	SpecialAbilityUpdate::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void WeaponSetSpecialAbilityUpdate::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	SpecialAbilityUpdate::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void WeaponSetSpecialAbilityUpdate::loadPostProcess( void )
{
	SpecialAbilityUpdate::loadPostProcess();
}
