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

// FILE: SpawnUnitBehavior.h //////////////////////////////////////////////////////////////////////
// Desc:   Creates a unit
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _SPAWNUNITBEHAVIOR_H_
#define _SPAWNUNITBEHAVIOR_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "GameLogic/Module/UpdateModule.h"

// The names of the members are guessed.

//-------------------------------------------------------------------------------------------------
class SpawnUnitBehaviorModuleData : public UpdateModuleData
{
public:
	AsciiString m_unitName;
	AsciiString m_unitCommand;
	Bool m_spawnOnce;

	SpawnUnitBehaviorModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: it creates nothing */
//-------------------------------------------------------------------------------------------------
class SpawnUnitBehavior : public UpdateModule
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( SpawnUnitBehavior, "SpawnUnitBehavior" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( SpawnUnitBehavior, SpawnUnitBehaviorModuleData )

public:

	SpawnUnitBehavior( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration

	virtual UpdateSleepTime update();
};

#endif // _SPAWNUNITBEHAVIOR_H_
