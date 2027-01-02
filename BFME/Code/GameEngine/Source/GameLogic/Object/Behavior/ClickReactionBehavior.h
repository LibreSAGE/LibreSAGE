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

// FILE: ClickReactionBehavior.h //////////////////////////////////////////////////////////////////
// Desc:   Lets a unit react when the player clicks it several times
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _CLICKREACTIONBEHAVIOR_H_
#define _CLICKREACTIONBEHAVIOR_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "GameLogic/Module/UpdateModule.h"

// The names of the members are guessed.

//-------------------------------------------------------------------------------------------------
class ClickReactionBehaviorModuleData : public UpdateModuleData
{
public:
	Int m_clickReactionTimer;
	Int m_reactionFrames1;
	Int m_reactionFrames2;
	Int m_reactionFrames3;
	Int m_reactionFrames4;
	Int m_reactionFrames5;

	ClickReactionBehaviorModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: it does not react */
//-------------------------------------------------------------------------------------------------
class ClickReactionBehavior : public UpdateModule
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( ClickReactionBehavior, "ClickReactionBehavior" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( ClickReactionBehavior, ClickReactionBehaviorModuleData )

public:

	ClickReactionBehavior( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration

	virtual UpdateSleepTime update();
};

#endif // _CLICKREACTIONBEHAVIOR_H_
