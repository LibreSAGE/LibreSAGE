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

// FILE: LevelGrantSpecialPower.h /////////////////////////////////////////////////////////////////
// Desc:   Gives experience to the units around an object
//         The name of the module comes from the original, that of this file is guessed.
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _LEVELGRANTSPECIALPOWER_H_
#define _LEVELGRANTSPECIALPOWER_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include <vector>
#include "GameLogic/Module/SpecialAbilityUpdate.h"

// The names of the members are guessed.

class FXList;

//-------------------------------------------------------------------------------------------------
class LevelGrantSpecialPowerModuleData : public SpecialAbilityUpdateModuleData
{
public:
	Int m_numberOfLevels;
	Int m_experience;
	Real m_radiusEffect;
	const FXList* m_levelFX;
	std::vector<AsciiString> m_acceptanceFilter;	///< the types of object it names, see ObjectFilter.cpp
	KindOfMaskType m_affectsKindOf;
	Bool m_useKindOf;	///< uses AffectsKindOf

	LevelGrantSpecialPowerModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: it behaves like a SpecialAbilityUpdate */
//-------------------------------------------------------------------------------------------------
class LevelGrantSpecialPower : public SpecialAbilityUpdate
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( LevelGrantSpecialPower, "LevelGrantSpecialPower" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( LevelGrantSpecialPower, LevelGrantSpecialPowerModuleData )

public:

	LevelGrantSpecialPower( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration
};

#endif // _LEVELGRANTSPECIALPOWER_H_
