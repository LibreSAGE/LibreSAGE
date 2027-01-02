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

// FILE: RampageBehavior.h ////////////////////////////////////////////////////////////////////////
// Desc:   Lets a wounded unit attack everybody
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _RAMPAGEBEHAVIOR_H_
#define _RAMPAGEBEHAVIOR_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include <vector>
#include "GameLogic/Module/UpdateModule.h"

// The names of the members are guessed.

//-------------------------------------------------------------------------------------------------
class RampageBehaviorModuleData : public UpdateModuleData
{
public:
	Real m_rampageHealthThreshold;
	Int m_rampageLifeTimer;
	Int m_rampageAngryLifeTimer;
	Int m_rampageResetTimer;
	Real m_rampageEnemyCheckRange;
	Int m_rampageEnemyThreshold;
	std::vector<AsciiString> m_requiredUpgrades;	///< names of the upgrades

	RampageBehaviorModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: it does not rampage. The data of the original does not use it */
//-------------------------------------------------------------------------------------------------
class RampageBehavior : public UpdateModule
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( RampageBehavior, "RampageBehavior" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( RampageBehavior, RampageBehaviorModuleData )

public:

	RampageBehavior( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration

	virtual UpdateSleepTime update();
};

#endif // _RAMPAGEBEHAVIOR_H_
