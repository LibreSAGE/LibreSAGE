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

// FILE: ToggleHiddenSpecialAbilityUpdate.h ///////////////////////////////////////////////////////
// Desc:   Hides an object, such as a hero with an elven cloak
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _TOGGLEHIDDENSPECIALABILITYUPDATE_H_
#define _TOGGLEHIDDENSPECIALABILITYUPDATE_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "GameLogic/Module/SpecialAbilityUpdate.h"

//-------------------------------------------------------------------------------------------------
/** @todo only read: it behaves like a SpecialAbilityUpdate */
//-------------------------------------------------------------------------------------------------
class ToggleHiddenSpecialAbilityUpdate : public SpecialAbilityUpdate
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( ToggleHiddenSpecialAbilityUpdate, "ToggleHiddenSpecialAbilityUpdate" )
	MAKE_STANDARD_MODULE_MACRO( ToggleHiddenSpecialAbilityUpdate )

public:

	ToggleHiddenSpecialAbilityUpdate( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration
};

#endif // _TOGGLEHIDDENSPECIALABILITYUPDATE_H_
