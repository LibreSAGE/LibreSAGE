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

// FILE: ClearanceTestingSlowDeathBehavior.h //////////////////////////////////////////////////////
// Desc:   A slow death that needs free space, such as for a tower that falls over
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _CLEARANCETESTINGSLOWDEATHBEHAVIOR_H_
#define _CLEARANCETESTINGSLOWDEATHBEHAVIOR_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "Common/Geometry.h"
#include "GameLogic/Module/SlowDeathBehavior.h"

// The names of the members are guessed.

//-------------------------------------------------------------------------------------------------
class ClearanceTestingSlowDeathBehaviorModuleData : public SlowDeathBehaviorModuleData
{
public:
	Coord3D m_clearanceGeometryOffset;
	Real m_clearanceMaxHeight;
	Real m_clearanceMaxHeightFraction;
	Real m_clearanceMinHeight;
	Real m_clearanceMinHeightFraction;
	GeometryInfo m_clearanceGeometry;

	ClearanceTestingSlowDeathBehaviorModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: it does not test the space and dies like a SlowDeathBehavior */
//-------------------------------------------------------------------------------------------------
class ClearanceTestingSlowDeathBehavior : public SlowDeathBehavior
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( ClearanceTestingSlowDeathBehavior, "ClearanceTestingSlowDeathBehavior" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( ClearanceTestingSlowDeathBehavior, ClearanceTestingSlowDeathBehaviorModuleData )

public:

	ClearanceTestingSlowDeathBehavior( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration
};

#endif // _CLEARANCETESTINGSLOWDEATHBEHAVIOR_H_
