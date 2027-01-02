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

// FILE: GarrisonUpgrade.h ////////////////////////////////////////////////////////////////////////
// Desc:   Presumably allows units to garrison an object. The data of the original does not use it
//         The name of the module comes from the original, that of this file is guessed.
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _GARRISONUPGRADE_H_
#define _GARRISONUPGRADE_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "GameLogic/Module/UpgradeModule.h"

//-------------------------------------------------------------------------------------------------
/** @todo does nothing yet */
//-------------------------------------------------------------------------------------------------
class GarrisonUpgrade : public UpgradeModule
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( GarrisonUpgrade, "GarrisonUpgrade" )
	MAKE_STANDARD_MODULE_MACRO( GarrisonUpgrade )

public:

	GarrisonUpgrade( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration

protected:

	virtual void upgradeImplementation( void );		///< Here's the actual work of Upgrading
	virtual Bool isSubObjectsUpgrade() { return false; }
};

#endif // _GARRISONUPGRADE_H_
