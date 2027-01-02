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

// FILE: SlaughterHordeContain.h //////////////////////////////////////////////////////////////////
// Desc:   A building that turns the units that enter into resources
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _SLAUGHTERHORDECONTAIN_H_
#define _SLAUGHTERHORDECONTAIN_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "GameLogic/Object/Contain/HordeContain/HordeGarrisonContain.h"

// The names of the members are guessed.

//-------------------------------------------------------------------------------------------------
class SlaughterHordeContainModuleData : public HordeGarrisonContainModuleData
{
public:
	Real m_cashBackPercent;	///< of the cost of a unit

	SlaughterHordeContainModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: it behaves like a GarrisonContain. Nobody is slaughtered */
//-------------------------------------------------------------------------------------------------
class SlaughterHordeContain : public HordeGarrisonContain
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( SlaughterHordeContain, "SlaughterHordeContain" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( SlaughterHordeContain, SlaughterHordeContainModuleData )

public:

	SlaughterHordeContain( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration
};

#endif // _SLAUGHTERHORDECONTAIN_H_
