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

// FILE: SlaveWatcherBehavior.h ///////////////////////////////////////////////////////////////////
// Desc:   Changes the upgrades of an object when its slave dies
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _SLAVEWATCHERBEHAVIOR_H_
#define _SLAVEWATCHERBEHAVIOR_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "GameLogic/Module/UpdateModule.h"

// The names of the members are guessed.

//-------------------------------------------------------------------------------------------------
class SlaveWatcherBehaviorModuleData : public UpdateModuleData
{
public:
	AsciiString m_removeUpgrade;	///< name of the upgrade
	AsciiString m_grantUpgrade;	///< name of the upgrade

	SlaveWatcherBehaviorModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: the upgrades stay as they are */
//-------------------------------------------------------------------------------------------------
class SlaveWatcherBehavior : public UpdateModule
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( SlaveWatcherBehavior, "SlaveWatcherBehavior" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( SlaveWatcherBehavior, SlaveWatcherBehaviorModuleData )

public:

	SlaveWatcherBehavior( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration

	virtual UpdateSleepTime update();
};

#endif // _SLAVEWATCHERBEHAVIOR_H_
