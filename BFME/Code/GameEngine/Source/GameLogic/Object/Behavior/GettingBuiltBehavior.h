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

// FILE: GettingBuiltBehavior.h ///////////////////////////////////////////////////////////////////
// Desc:   Lets a building build, repair and rebuild itself
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _GETTINGBUILTBEHAVIOR_H_
#define _GETTINGBUILTBEHAVIOR_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "GameLogic/Module/UpdateModule.h"

// The names of the members are guessed.

class WeaponTemplate;

//-------------------------------------------------------------------------------------------------
class GettingBuiltBehaviorModuleData : public UpdateModuleData
{
public:
	AsciiString m_workerName;
	AsciiString m_evilWorkerName;
	Bool m_testFaction;	///< chooses the worker by the side
	Real m_spawnTimer;
	Bool m_rebuildWhenDead;
	const WeaponTemplate* m_healWeapon;
	Real m_rebuildTimeSeconds;
	DynamicAudioEventRTS* m_selfBuildingLoop;
	DynamicAudioEventRTS* m_selfRepairFromDamageLoop;
	DynamicAudioEventRTS* m_selfRepairFromRubbleLoop;
	Real m_percentOfBuildCostToRebuildPristine;
	Real m_percentOfBuildCostToRebuildDamaged;
	Real m_percentOfBuildCostToRebuildReallyDamaged;
	Real m_percentOfBuildCostToRebuildRubble;

	GettingBuiltBehaviorModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: the building is there at once */
//-------------------------------------------------------------------------------------------------
class GettingBuiltBehavior : public UpdateModule
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( GettingBuiltBehavior, "GettingBuiltBehavior" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( GettingBuiltBehavior, GettingBuiltBehaviorModuleData )

public:

	GettingBuiltBehavior( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration

	virtual UpdateSleepTime update();
};

#endif // _GETTINGBUILTBEHAVIOR_H_
