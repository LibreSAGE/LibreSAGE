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

// FILE: AnimalAIUpdate.h /////////////////////////////////////////////////////////////////////////
// Desc:   Lets an animal wander around and flee
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _ANIMALAIUPDATE_H_
#define _ANIMALAIUPDATE_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "GameLogic/Module/AIUpdate.h"

// The names of the members are guessed.

//-------------------------------------------------------------------------------------------------
class AnimalAIUpdateModuleData : public AIUpdateModuleData
{
public:
	Int m_fleeRange;	///< flees from objects that are closer than this
	Int m_fleeDistance;
	Int m_wanderPercentage;	///< probability, 0 to 100
	Int m_maxWanderDistance;	///< of one walk
	Int m_maxWanderRadius;
	Int m_updateTimer;	///< between two decisions. The original does not convert it
	Bool m_afraidOfCastles;

	AnimalAIUpdateModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: it behaves like an AIUpdateInterface */
//-------------------------------------------------------------------------------------------------
class AnimalAIUpdate : public AIUpdateInterface
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( AnimalAIUpdate, "AnimalAIUpdate" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( AnimalAIUpdate, AnimalAIUpdateModuleData )

public:

	AnimalAIUpdate( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration
};

#endif // _ANIMALAIUPDATE_H_
