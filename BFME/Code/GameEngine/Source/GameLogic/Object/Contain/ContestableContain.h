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

// FILE: ContestableContain.h /////////////////////////////////////////////////////////////////////
// Desc:   A building that the enemy has to fight for
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _CONTESTABLECONTAIN_H_
#define _CONTESTABLECONTAIN_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "GameLogic/Object/Contain/HordeContain/HordeGarrisonContain.h"

// The names of the members are guessed.

//-------------------------------------------------------------------------------------------------
class ContestableContainModuleData : public HordeGarrisonContainModuleData
{
public:
	UnsignedByte m_maxAttackersPerTarget;

	ContestableContainModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: it behaves like a GarrisonContain. The enemy cannot enter */
//-------------------------------------------------------------------------------------------------
class ContestableContain : public HordeGarrisonContain
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( ContestableContain, "ContestableContain" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( ContestableContain, ContestableContainModuleData )

public:

	ContestableContain( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration
};

#endif // _CONTESTABLECONTAIN_H_
