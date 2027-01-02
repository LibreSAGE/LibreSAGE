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

// FILE: WeaponChangeSpecialPowerModule.h /////////////////////////////////////////////////////////
// Desc:   Switches a set of weapons on and off
//         The name of the module comes from the original, that of this file is guessed.
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _WEAPONCHANGESPECIALPOWERMODULE_H_
#define _WEAPONCHANGESPECIALPOWERMODULE_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "GameLogic/WeaponSetFlags.h"
#include "GameLogic/Module/SpecialPowerModule.h"

// The names of the members are guessed.

//-------------------------------------------------------------------------------------------------
class WeaponChangeSpecialPowerModuleModuleData : public SpecialPowerModuleData
{
public:
	WeaponSetFlags m_flagsUsedForToggle;
	Int m_toggleOnSleepFrames;
	Int m_toggleOffSleepFrames;
	AsciiString m_toggleOnAttributeModifier;	///< name of a ModifierList
	AsciiString m_toggleOffAttributeModifier;	///< name of a ModifierList

	WeaponChangeSpecialPowerModuleModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: it recharges, but has no effect */
//-------------------------------------------------------------------------------------------------
class WeaponChangeSpecialPowerModule : public SpecialPowerModule
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( WeaponChangeSpecialPowerModule, "WeaponChangeSpecialPowerModule" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( WeaponChangeSpecialPowerModule, WeaponChangeSpecialPowerModuleModuleData )

public:

	WeaponChangeSpecialPowerModule( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration
};

#endif // _WEAPONCHANGESPECIALPOWERMODULE_H_
