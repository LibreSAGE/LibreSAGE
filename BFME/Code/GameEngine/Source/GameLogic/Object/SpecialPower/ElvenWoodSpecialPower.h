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

// FILE: ElvenWoodSpecialPower.h //////////////////////////////////////////////////////////////////
// Desc:   Turns a part of the map into elven wood
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _ELVENWOODSPECIALPOWER_H_
#define _ELVENWOODSPECIALPOWER_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include <vector>
#include "GameLogic/Module/SpecialPowerModule.h"

// The names of the members and types are guessed.

class FXList;
class ObjectCreationList;

struct ElvenWoodObject
{
	AsciiString m_object;	///< name of an object
	Real m_value;	///< @todo find out what it is

	ElvenWoodObject() : m_value( 0.0f ) { }
};

//-------------------------------------------------------------------------------------------------
class ElvenWoodSpecialPowerModuleData : public SpecialPowerModuleData
{
public:
	AsciiString m_elvenGroveObject;	///< name of an object
	Int m_elvenNumObjects;
	Real m_elvenWoodRadius;
	const FXList* m_elvenWoodFX;
	const ObjectCreationList* m_elvenWoodOCL;
	std::vector<ElvenWoodObject> m_elvenWoodObjects;

	ElvenWoodSpecialPowerModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: it recharges, but has no effect */
//-------------------------------------------------------------------------------------------------
class ElvenWoodSpecialPower : public SpecialPowerModule
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( ElvenWoodSpecialPower, "ElvenWoodSpecialPower" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( ElvenWoodSpecialPower, ElvenWoodSpecialPowerModuleData )

public:

	ElvenWoodSpecialPower( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration
};

#endif // _ELVENWOODSPECIALPOWER_H_
