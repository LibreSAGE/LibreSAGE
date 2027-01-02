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

// FILE: CivilianSpawnUpdate.h ////////////////////////////////////////////////////////////////////
// Desc:   Creates civilians that run away, such as at the doors of a house
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _CIVILIANSPAWNUPDATE_H_
#define _CIVILIANSPAWNUPDATE_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include <vector>
#include "GameLogic/Module/UpdateModule.h"

// The names of the members are guessed.

//-------------------------------------------------------------------------------------------------
class CivilianSpawnUpdateModuleData : public UpdateModuleData
{
public:
	UnsignedInt m_spawnDelayTime;
	Int m_maximumDistance;
	std::vector<AsciiString> m_runToFilter;	///< the types of object it names, see ObjectFilter.cpp
	std::vector<AsciiString> m_civilians;	///< names of the objects

	CivilianSpawnUpdateModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: nobody is created */
//-------------------------------------------------------------------------------------------------
class CivilianSpawnUpdate : public UpdateModule
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( CivilianSpawnUpdate, "CivilianSpawnUpdate" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( CivilianSpawnUpdate, CivilianSpawnUpdateModuleData )

public:

	CivilianSpawnUpdate( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration

	virtual UpdateSleepTime update();
};

#endif // _CIVILIANSPAWNUPDATE_H_
