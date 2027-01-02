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

// FILE: DualWeaponBehavior.h /////////////////////////////////////////////////////////////////////
// Desc:   Switches between the weapons for close and for long range
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _DUALWEAPONBEHAVIOR_H_
#define _DUALWEAPONBEHAVIOR_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "GameLogic/Module/UpdateModule.h"

// The names of the members are guessed.

//-------------------------------------------------------------------------------------------------
class DualWeaponBehaviorModuleData : public UpdateModuleData
{
public:
	Real m_switchWeaponOnCloseRangeDistance;
	Bool m_useCloseRangeWhileMounted;
	UnsignedInt m_minimumSwitchTime;
	Bool m_useHordeRangeWeapon;
	Bool m_useRealVictimRange;

	DualWeaponBehaviorModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: it does not switch */
//-------------------------------------------------------------------------------------------------
class DualWeaponBehavior : public UpdateModule
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( DualWeaponBehavior, "DualWeaponBehavior" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( DualWeaponBehavior, DualWeaponBehaviorModuleData )

public:

	DualWeaponBehavior( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration

	virtual UpdateSleepTime update();
};

#endif // _DUALWEAPONBEHAVIOR_H_
