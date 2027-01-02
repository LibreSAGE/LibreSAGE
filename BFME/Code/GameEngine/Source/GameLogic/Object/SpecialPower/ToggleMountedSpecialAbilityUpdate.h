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

// FILE: ToggleMountedSpecialAbilityUpdate.h //////////////////////////////////////////////////////
// Desc:   Lets a hero mount or dismount
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _TOGGLEMOUNTEDSPECIALABILITYUPDATE_H_
#define _TOGGLEMOUNTEDSPECIALABILITYUPDATE_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "GameLogic/Module/SpecialAbilityUpdate.h"

// The names of the members are guessed.

//-------------------------------------------------------------------------------------------------
class ToggleMountedSpecialAbilityUpdateModuleData : public SpecialAbilityUpdateModuleData
{
public:
	Real m_opacityTarget;
	Bool m_triggerInstantlyOnCreate;
	Bool m_cancelDisguiseWhenDismounting;

	ToggleMountedSpecialAbilityUpdateModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: it behaves like a SpecialAbilityUpdate. In the original it is a create module, too */
//-------------------------------------------------------------------------------------------------
class ToggleMountedSpecialAbilityUpdate : public SpecialAbilityUpdate
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( ToggleMountedSpecialAbilityUpdate, "ToggleMountedSpecialAbilityUpdate" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( ToggleMountedSpecialAbilityUpdate, ToggleMountedSpecialAbilityUpdateModuleData )

public:

	ToggleMountedSpecialAbilityUpdate( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration
};

#endif // _TOGGLEMOUNTEDSPECIALABILITYUPDATE_H_
