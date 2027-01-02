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

// FILE: CivilianSpawnCollide.h ///////////////////////////////////////////////////////////////////
// Desc:   Deletes the civilians that run into the object, such as the door of a house
//         The name of the module comes from the original, that of this file is guessed.
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _CIVILIANSPAWNCOLLIDE_H_
#define _CIVILIANSPAWNCOLLIDE_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include <vector>
#include "GameLogic/Module/CollideModule.h"

// The names of the members are guessed.

//-------------------------------------------------------------------------------------------------
class CivilianSpawnCollideModuleData : public CollideModuleData
{
public:
	std::vector<AsciiString> m_deleteObjectFilter;		///< the types of object it names, see ObjectFilter.cpp

	CivilianSpawnCollideModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: nobody is deleted */
//-------------------------------------------------------------------------------------------------
class CivilianSpawnCollide : public CollideModule
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( CivilianSpawnCollide, "CivilianSpawnCollide" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( CivilianSpawnCollide, CivilianSpawnCollideModuleData )

public:

	CivilianSpawnCollide( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration

	virtual void onCollide( Object *other, const Coord3D *loc, const Coord3D *normal );
};

#endif // _CIVILIANSPAWNCOLLIDE_H_
