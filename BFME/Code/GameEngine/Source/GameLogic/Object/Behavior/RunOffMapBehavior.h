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

// FILE: RunOffMapBehavior.h //////////////////////////////////////////////////////////////////////
// Desc:   Lets a unit leave the map
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _RUNOFFMAPBEHAVIOR_H_
#define _RUNOFFMAPBEHAVIOR_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "GameLogic/Module/BehaviorModule.h"

// The names of the members are guessed.

//-------------------------------------------------------------------------------------------------
class RunOffMapBehaviorModuleData : public BehaviorModuleData
{
public:
	Bool m_requiresSpecificTrigger;
	AsciiString m_runOffMapWaypointName;
	Bool m_dieOnMap;
	Coord2D m_runToLocation;

	RunOffMapBehaviorModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: it stays */
//-------------------------------------------------------------------------------------------------
class RunOffMapBehavior : public BehaviorModule
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( RunOffMapBehavior, "RunOffMapBehavior" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( RunOffMapBehavior, RunOffMapBehaviorModuleData )

public:

	RunOffMapBehavior( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration
};

#endif // _RUNOFFMAPBEHAVIOR_H_
