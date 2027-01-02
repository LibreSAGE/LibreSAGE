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

// FILE: TemporarilyDefectUpdate.h ////////////////////////////////////////////////////////////////
// Desc:   Gives an object to another player for some time
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _TEMPORARILYDEFECTUPDATE_H_
#define _TEMPORARILYDEFECTUPDATE_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "GameLogic/Module/UpdateModule.h"

// The names of the members are guessed.

//-------------------------------------------------------------------------------------------------
class TemporarilyDefectUpdateModuleData : public UpdateModuleData
{
public:
	UnsignedInt m_defectDuration;

	TemporarilyDefectUpdateModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: it stays with its player */
//-------------------------------------------------------------------------------------------------
class TemporarilyDefectUpdate : public UpdateModule
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( TemporarilyDefectUpdate, "TemporarilyDefectUpdate" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( TemporarilyDefectUpdate, TemporarilyDefectUpdateModuleData )

public:

	TemporarilyDefectUpdate( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration

	virtual UpdateSleepTime update();
};

#endif // _TEMPORARILYDEFECTUPDATE_H_
