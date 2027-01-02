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

// FILE: DetachableRiderBody.h ////////////////////////////////////////////////////////////////////
// Desc:   The body of a horse, which can live on without its rider
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _DETACHABLERIDERBODY_H_
#define _DETACHABLERIDERBODY_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "GameLogic/Module/UpgradeModule.h"
#include "GameLogic/Module/ActiveBody.h"

// The names of the members are guessed.

//-------------------------------------------------------------------------------------------------
class DetachableRiderBodyModuleData : public ActiveBodyModuleData
{
public:
	UpgradeMuxData m_upgradeMuxData;
	Real m_healthPercentWhenRiderDies;
	Bool m_startsActive;							///< works without an upgrade
	Real m_riderlessDeathChance;

	DetachableRiderBodyModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: it dies like an ActiveBody, and the upgrade does nothing */
//-------------------------------------------------------------------------------------------------
class DetachableRiderBody : public ActiveBody
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( DetachableRiderBody, "DetachableRiderBody" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( DetachableRiderBody, DetachableRiderBodyModuleData )

public:

	DetachableRiderBody( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration
};

#endif // _DETACHABLERIDERBODY_H_
