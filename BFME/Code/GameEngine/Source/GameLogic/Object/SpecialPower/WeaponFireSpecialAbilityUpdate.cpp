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

// FILE: WeaponFireSpecialAbilityUpdate.cpp ///////////////////////////////////////////////////////
// Desc:   Fires a weapon that is only used for this ability
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "WeaponFireSpecialAbilityUpdate.h"

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
WeaponFireSpecialAbilityUpdateModuleData::WeaponFireSpecialAbilityUpdateModuleData()
{
	m_whichSpecialWeapon = 0;
	m_skipContinue = FALSE;
	m_busyForDuration = 0;
	m_needLivingTargets = FALSE;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void WeaponFireSpecialAbilityUpdateModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	SpecialAbilityUpdateModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "SpecialWeapon", INI::parseAsciiString, NULL, offsetof( WeaponFireSpecialAbilityUpdateModuleData, m_specialWeapon ) },
		{ "WhichSpecialWeapon", INI::parseInt, NULL, offsetof( WeaponFireSpecialAbilityUpdateModuleData, m_whichSpecialWeapon ) },
		{ "SkipContinue", INI::parseBool, NULL, offsetof( WeaponFireSpecialAbilityUpdateModuleData, m_skipContinue ) },
		{ "BusyForDuration", INI::parseDurationUnsignedInt, NULL, offsetof( WeaponFireSpecialAbilityUpdateModuleData, m_busyForDuration ) },
		{ "NeedLivingTargets", INI::parseBool, NULL, offsetof( WeaponFireSpecialAbilityUpdateModuleData, m_needLivingTargets ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
WeaponFireSpecialAbilityUpdate::WeaponFireSpecialAbilityUpdate( Thing *thing, const ModuleData* moduleData ) :
	SpecialAbilityUpdate( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
WeaponFireSpecialAbilityUpdate::~WeaponFireSpecialAbilityUpdate( void )
{
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void WeaponFireSpecialAbilityUpdate::crc( Xfer *xfer )
{
	SpecialAbilityUpdate::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void WeaponFireSpecialAbilityUpdate::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	SpecialAbilityUpdate::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void WeaponFireSpecialAbilityUpdate::loadPostProcess( void )
{
	SpecialAbilityUpdate::loadPostProcess();
}
