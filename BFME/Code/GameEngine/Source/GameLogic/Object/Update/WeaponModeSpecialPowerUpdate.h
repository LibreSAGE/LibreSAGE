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

// FILE: WeaponModeSpecialPowerUpdate.h ///////////////////////////////////////////////////////////
// Desc:   Gives an object another weapon and a modifier for some time
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _WEAPONMODESPECIALPOWERUPDATE_H_
#define _WEAPONMODESPECIALPOWERUPDATE_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "GameLogic/WeaponSet.h"
#include "GameLogic/WeaponSetFlags.h"
#include "GameLogic/Module/SpecialPowerUpdateModule.h"

// The names of the members are guessed.

//-------------------------------------------------------------------------------------------------
class WeaponModeSpecialPowerUpdateModuleData : public SpecialPowerUpdateModuleData
{
public:
	UnsignedInt m_duration;
	AsciiString m_attributeModifier;	///< name of a ModifierList
	WeaponSetFlags m_weaponSetFlags;
	WeaponSlotType m_lockWeaponSlot;	///< WEAPONSLOT_COUNT for none

	WeaponModeSpecialPowerUpdateModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: it does nothing. In the original it is a special power module, too */
//-------------------------------------------------------------------------------------------------
class WeaponModeSpecialPowerUpdate : public UpdateModule
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( WeaponModeSpecialPowerUpdate, "WeaponModeSpecialPowerUpdate" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( WeaponModeSpecialPowerUpdate, WeaponModeSpecialPowerUpdateModuleData )

public:

	WeaponModeSpecialPowerUpdate( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration

	virtual UpdateSleepTime update();
};

#endif // _WEAPONMODESPECIALPOWERUPDATE_H_
