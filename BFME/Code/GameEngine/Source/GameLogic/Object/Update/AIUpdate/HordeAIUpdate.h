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

// FILE: HordeAIUpdate.h //////////////////////////////////////////////////////////////////////////
// Desc:   The AI of a horde, which leads its members
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _HORDEAIUPDATE_H_
#define _HORDEAIUPDATE_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "GameLogic/Module/AIUpdate.h"

//-------------------------------------------------------------------------------------------------
/** @todo only read: it behaves like an AIUpdateInterface and leads nobody */
//-------------------------------------------------------------------------------------------------
class HordeAIUpdate : public AIUpdateInterface
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( HordeAIUpdate, "HordeAIUpdate" )
	MAKE_STANDARD_MODULE_MACRO( HordeAIUpdate )

public:

	HordeAIUpdate( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration
};

#endif // _HORDEAIUPDATE_H_
