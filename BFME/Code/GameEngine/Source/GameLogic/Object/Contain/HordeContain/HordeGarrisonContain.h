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

// FILE: HordeGarrisonContain.h ///////////////////////////////////////////////////////////////////
// Desc:   A building that hordes can garrison
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _HORDEGARRISONCONTAIN_H_
#define _HORDEGARRISONCONTAIN_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "GameLogic/Module/GarrisonContain.h"

// The names of the members are guessed.

//-------------------------------------------------------------------------------------------------
class HordeGarrisonContainModuleData : public GarrisonContainModuleData
{
public:
	Int m_maxHordeCapacity;
	UnsignedInt m_exitDelay;
	Coord3D m_entryOffset;
	Coord3D m_entryPosition;
	Coord3D m_exitOffset;

	HordeGarrisonContainModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: it behaves like a GarrisonContain, hordes are not handled */
//-------------------------------------------------------------------------------------------------
class HordeGarrisonContain : public GarrisonContain
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( HordeGarrisonContain, "HordeGarrisonContain" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( HordeGarrisonContain, HordeGarrisonContainModuleData )

public:

	HordeGarrisonContain( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration
};

#endif // _HORDEGARRISONCONTAIN_H_
