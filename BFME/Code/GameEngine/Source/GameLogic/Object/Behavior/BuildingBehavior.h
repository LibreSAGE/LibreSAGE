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

// FILE: BuildingBehavior.h ///////////////////////////////////////////////////////////////////////
// Desc:   Switches the windows and the fires of a building on and off
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _BUILDINGBEHAVIOR_H_
#define _BUILDINGBEHAVIOR_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include <vector>
#include "GameLogic/Module/UpdateModule.h"

// The names of the members are guessed.

//-------------------------------------------------------------------------------------------------
class BuildingBehaviorModuleData : public UpdateModuleData
{
public:
	AsciiString m_nightWindowName;	///< name of the subobject
	AsciiString m_fireWindowName;	///< name of the subobject
	AsciiString m_glowWindowName;	///< name of the subobject
	std::vector<AsciiString> m_fireNames;	///< names of the subobjects

	BuildingBehaviorModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: they stay as they are */
//-------------------------------------------------------------------------------------------------
class BuildingBehavior : public UpdateModule
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( BuildingBehavior, "BuildingBehavior" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( BuildingBehavior, BuildingBehaviorModuleData )

public:

	BuildingBehavior( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration

	virtual UpdateSleepTime update();
};

#endif // _BUILDINGBEHAVIOR_H_
