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

// FILE: RespawnBody.h ////////////////////////////////////////////////////////////////////////////
// Desc:   The body of a hero, who can come back after dying
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _RESPAWNBODY_H_
#define _RESPAWNBODY_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include <vector>
#include "GameLogic/Module/ActiveBody.h"

// The names of the members are guessed.

//-------------------------------------------------------------------------------------------------
class RespawnBodyModuleData : public ActiveBodyModuleData
{
public:
	std::vector<AsciiString> m_permanentlyKilledByFilter;	///< the types of object it names, see ObjectFilter.cpp
	Bool m_canRespawn;

	RespawnBodyModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: it dies like an ActiveBody */
//-------------------------------------------------------------------------------------------------
class RespawnBody : public ActiveBody
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( RespawnBody, "RespawnBody" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( RespawnBody, RespawnBodyModuleData )

public:

	RespawnBody( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration
};

#endif // _RESPAWNBODY_H_
