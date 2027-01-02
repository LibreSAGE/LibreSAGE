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

// FILE: MonsterDockUpdate.h //////////////////////////////////////////////////////////////////////
// Desc:   Presumably lets monsters dock at a building
//         The name of the module comes from the original, that of this file is guessed.
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _MONSTERDOCKUPDATE_H_
#define _MONSTERDOCKUPDATE_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include <vector>
#include "GameLogic/Module/DockUpdate.h"

// The names of the members are guessed.

//-------------------------------------------------------------------------------------------------
class MonsterDockUpdateModuleData : public DockUpdateModuleData
{
public:
	std::vector<AsciiString> m_dockableObjectFilter;	///< the types of object it names, see ObjectFilter.cpp
	UnsignedInt m_dockedAnimationTime;

	MonsterDockUpdateModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: nobody can dock. The data of the original does not use it */
//-------------------------------------------------------------------------------------------------
class MonsterDockUpdate : public DockUpdate
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( MonsterDockUpdate, "MonsterDockUpdate" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( MonsterDockUpdate, MonsterDockUpdateModuleData )

public:

	MonsterDockUpdate( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration

	virtual DockUpdateInterface* getDockUpdateInterface() { return this; }
	virtual Bool action( Object* docker, Object *drone = NULL );
};

#endif // _MONSTERDOCKUPDATE_H_
