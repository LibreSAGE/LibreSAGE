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

// FILE: ReplenishUnitsBehavior.h /////////////////////////////////////////////////////////////////
// Desc:   Brings new members to the hordes nearby
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _REPLENISHUNITSBEHAVIOR_H_
#define _REPLENISHUNITSBEHAVIOR_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "GameLogic/Module/UpgradeModule.h"
#include "GameLogic/Module/UpdateModule.h"

// The names of the members are guessed.

class FXList;

//-------------------------------------------------------------------------------------------------
class ReplenishUnitsBehaviorModuleData : public UpdateModuleData
{
public:
	Bool m_startsActive;
	UnsignedInt m_replenishDelay;
	Real m_replenishRadius;
	Real m_noReplenishIfEnemyWithinRadius;
	const FXList* m_replenishFXList;
	ObjectStatusMaskType m_replenishStatii;
	Bool m_replenishHordeMembersOnly;
	UpgradeMuxData m_upgradeMuxData;

	ReplenishUnitsBehaviorModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: nobody comes. In the original it is an upgrade module, too */
//-------------------------------------------------------------------------------------------------
class ReplenishUnitsBehavior : public UpdateModule
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( ReplenishUnitsBehavior, "ReplenishUnitsBehavior" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( ReplenishUnitsBehavior, ReplenishUnitsBehaviorModuleData )

public:

	ReplenishUnitsBehavior( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration

	virtual UpdateSleepTime update();
};

#endif // _REPLENISHUNITSBEHAVIOR_H_
