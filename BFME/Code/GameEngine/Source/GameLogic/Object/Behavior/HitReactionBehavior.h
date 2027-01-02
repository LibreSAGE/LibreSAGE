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

// FILE: HitReactionBehavior.h ////////////////////////////////////////////////////////////////////
// Desc:   Lets an object react to a hit, depending on the damage
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _HITREACTIONBEHAVIOR_H_
#define _HITREACTIONBEHAVIOR_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "GameLogic/Module/UpdateModule.h"

// The names of the members are guessed.

//-------------------------------------------------------------------------------------------------
class HitReactionBehaviorModuleData : public UpdateModuleData
{
public:
	UnsignedInt m_hitReactionLifeTimer1;
	UnsignedInt m_hitReactionLifeTimer2;
	UnsignedInt m_hitReactionLifeTimer3;
	Real m_hitReactionThreshold1;	///< damage of the hit
	Real m_hitReactionThreshold2;
	Real m_hitReactionThreshold3;
	Bool m_fastHitsResetReaction;
	Bool m_hitsParalyze;

	HitReactionBehaviorModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: it does not react */
//-------------------------------------------------------------------------------------------------
class HitReactionBehavior : public UpdateModule
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( HitReactionBehavior, "HitReactionBehavior" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( HitReactionBehavior, HitReactionBehaviorModuleData )

public:

	HitReactionBehavior( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration

	virtual UpdateSleepTime update();
};

#endif // _HITREACTIONBEHAVIOR_H_
