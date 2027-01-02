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

// FILE: SiegeEngineContain.h /////////////////////////////////////////////////////////////////////
// Desc:   A siege engine that is moved by a crew
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _SIEGEENGINECONTAIN_H_
#define _SIEGEENGINECONTAIN_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include <vector>
#include "GameLogic/Module/TransportContain.h"

// The names of the members are guessed.

//-------------------------------------------------------------------------------------------------
class SiegeEngineContainModuleData : public TransportContainModuleData
{
public:
	std::vector<AsciiString> m_crewFilter;	///< the types of object it names, see ObjectFilter.cpp
	Int m_crewMax;
	Real m_speedPercentPerCrew;
	Bool m_crewAllowedToFire;
	ObjectStatusMaskType m_objectStatusOfCrew;
	Bool m_transferSelection;	///< to the crew
	InitialPayload m_initialCrew;

	SiegeEngineContainModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: it behaves like a TransportContain. There is no crew */
//-------------------------------------------------------------------------------------------------
class SiegeEngineContain : public TransportContain
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( SiegeEngineContain, "SiegeEngineContain" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( SiegeEngineContain, SiegeEngineContainModuleData )

public:

	SiegeEngineContain( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration
};

#endif // _SIEGEENGINECONTAIN_H_
