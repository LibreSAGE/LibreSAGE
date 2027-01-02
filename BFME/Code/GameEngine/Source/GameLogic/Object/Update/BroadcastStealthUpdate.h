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

// FILE: BroadcastStealthUpdate.h /////////////////////////////////////////////////////////////////
// Desc:   Hides the objects around an object
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _BROADCASTSTEALTHUPDATE_H_
#define _BROADCASTSTEALTHUPDATE_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "GameLogic/Module/UpgradeModule.h"
#include "GameLogic/Module/UpdateModule.h"

// The names of the members are guessed.

//-------------------------------------------------------------------------------------------------
class BroadcastStealthUpdateModuleData : public UpdateModuleData
{
public:
	KindOfMaskType m_allowKindOf;
	Real m_radius;
	Int m_delayBetweenUpdates;
	UpgradeMuxData m_upgradeMuxData;

	BroadcastStealthUpdateModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: nobody is hidden. The data of the original does not use it */
//-------------------------------------------------------------------------------------------------
class BroadcastStealthUpdate : public UpdateModule
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( BroadcastStealthUpdate, "BroadcastStealthUpdate" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( BroadcastStealthUpdate, BroadcastStealthUpdateModuleData )

public:

	BroadcastStealthUpdate( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration

	virtual UpdateSleepTime update();
};

#endif // _BROADCASTSTEALTHUPDATE_H_
