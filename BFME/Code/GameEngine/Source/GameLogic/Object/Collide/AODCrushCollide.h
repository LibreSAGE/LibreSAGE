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

// FILE: AODCrushCollide.h ////////////////////////////////////////////////////////////////////////
// Desc:   The army of the dead hurts everything it runs through
//         The name of the module comes from the original, that of this file is guessed.
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _AODCRUSHCOLLIDE_H_
#define _AODCRUSHCOLLIDE_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include <vector>
#include "GameLogic/Damage.h"
#include "GameLogic/Module/CollideModule.h"

// The names of the members are guessed.

class FXList;
class ObjectCreationList;

//-------------------------------------------------------------------------------------------------
class AODCrushCollideModuleData : public CollideModuleData
{
public:
	// What to play and create, depending on the size of the other object
	const FXList* m_smallFXList;
	const ObjectCreationList* m_smallObjectCreationList;
	const FXList* m_mediumFXList;
	const ObjectCreationList* m_mediumObjectCreationList;
	const FXList* m_largeFXList;
	const ObjectCreationList* m_largeObjectCreationList;

	// Damage to the other object
	DamageType m_damageType;
	DeathType m_deathType;
	Real m_damage;

	// Damage to the objects of m_specialObject
	DamageType m_specialDamageType;
	DeathType m_specialDeathType;
	Real m_specialDamage;

	// Damage to the object itself
	DamageType m_selfDamageType;
	DeathType m_selfDeathType;
	Real m_selfDamage;

	std::vector<AsciiString> m_specialObject;		///< the types of object it names, see ObjectFilter.cpp

	AODCrushCollideModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: nothing gets hurt. In the original it is an update, too */
//-------------------------------------------------------------------------------------------------
class AODCrushCollide : public CollideModule
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( AODCrushCollide, "AODCrushCollide" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( AODCrushCollide, AODCrushCollideModuleData )

public:

	AODCrushCollide( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration

	virtual void onCollide( Object *other, const Coord3D *loc, const Coord3D *normal );
};

#endif // _AODCRUSHCOLLIDE_H_
