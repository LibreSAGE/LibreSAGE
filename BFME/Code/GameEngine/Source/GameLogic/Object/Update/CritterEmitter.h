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

// FILE: CritterEmitter.h /////////////////////////////////////////////////////////////////////////
// Desc:   Scares up animals, such as birds, when something comes near
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _CRITTEREMITTER_H_
#define _CRITTEREMITTER_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include <vector>
#include "GameLogic/Module/UpdateModule.h"

// The names of the members are guessed.

class FXList;
class ObjectCreationList;

//-------------------------------------------------------------------------------------------------
class CritterEmitterUpdateModuleData : public UpdateModuleData
{
public:
	UnsignedInt m_reloadTime;
	std::vector<const FXList*> m_fxLists;
	std::vector<const ObjectCreationList*> m_spawnObjects;

	CritterEmitterUpdateModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: there are no animals. In the original it is a collide module, too */
//-------------------------------------------------------------------------------------------------
class CritterEmitterUpdate : public UpdateModule
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( CritterEmitterUpdate, "CritterEmitterUpdate" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( CritterEmitterUpdate, CritterEmitterUpdateModuleData )

public:

	CritterEmitterUpdate( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration

	virtual UpdateSleepTime update();
};

#endif // _CRITTEREMITTER_H_
