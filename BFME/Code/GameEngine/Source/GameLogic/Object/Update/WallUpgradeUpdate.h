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

// FILE: WallUpgradeUpdate.h //////////////////////////////////////////////////////////////////////
// Desc:   Presumably handles the upgrades of a wall
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _WALLUPGRADEUPDATE_H_
#define _WALLUPGRADEUPDATE_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "GameLogic/Module/UpdateModule.h"

//-------------------------------------------------------------------------------------------------
/** @todo does nothing yet. In the original it is a damage module, too */
//-------------------------------------------------------------------------------------------------
class WallUpgradeUpdate : public UpdateModule
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( WallUpgradeUpdate, "WallUpgradeUpdate" )
	MAKE_STANDARD_MODULE_MACRO( WallUpgradeUpdate )

public:

	WallUpgradeUpdate( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration

	virtual UpdateSleepTime update();
};

#endif // _WALLUPGRADEUPDATE_H_
