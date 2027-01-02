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

// FILE: SpecialEnemySenseUpdate.h ////////////////////////////////////////////////////////////////
// Desc:   Lets a unit sense certain enemies, such as Sting with orcs
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _SPECIALENEMYSENSEUPDATE_H_
#define _SPECIALENEMYSENSEUPDATE_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include <vector>
#include "GameLogic/Module/UpdateModule.h"

// The names of the members are guessed.

//-------------------------------------------------------------------------------------------------
class SpecialEnemySenseUpdateModuleData : public UpdateModuleData
{
public:
	std::vector<AsciiString> m_specialEnemyFilter;	///< the types of object it names, see ObjectFilter.cpp
	Real m_scanRange;
	UnsignedInt m_scanInterval;

	SpecialEnemySenseUpdateModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: it senses nobody */
//-------------------------------------------------------------------------------------------------
class SpecialEnemySenseUpdate : public UpdateModule
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( SpecialEnemySenseUpdate, "SpecialEnemySenseUpdate" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( SpecialEnemySenseUpdate, SpecialEnemySenseUpdateModuleData )

public:

	SpecialEnemySenseUpdate( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration

	virtual UpdateSleepTime update();
};

#endif // _SPECIALENEMYSENSEUPDATE_H_
