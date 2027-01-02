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

// FILE: GrabPassengerSpecialPower.h //////////////////////////////////////////////////////////////
// Desc:   Lets a monster grab a unit, a tree or a piece of a building
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _GRABPASSENGERSPECIALPOWER_H_
#define _GRABPASSENGERSPECIALPOWER_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "GameLogic/Module/SpecialPowerModule.h"

// The names of the members are guessed.

//-------------------------------------------------------------------------------------------------
class GrabPassengerSpecialPowerModuleData : public SpecialPowerModuleData
{
public:
	Real m_grabRadius;
	Bool m_allowTree;

	GrabPassengerSpecialPowerModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: it recharges, but has no effect */
//-------------------------------------------------------------------------------------------------
class GrabPassengerSpecialPower : public SpecialPowerModule
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( GrabPassengerSpecialPower, "GrabPassengerSpecialPower" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( GrabPassengerSpecialPower, GrabPassengerSpecialPowerModuleData )

public:

	GrabPassengerSpecialPower( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration
};

#endif // _GRABPASSENGERSPECIALPOWER_H_
