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

// FILE: ProductionSpeedBonus.h ///////////////////////////////////////////////////////////////////
// Desc:   Speeds up the production of some objects
//         The name of the module comes from the original, that of this file is guessed.
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _PRODUCTIONSPEEDBONUS_H_
#define _PRODUCTIONSPEEDBONUS_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include <vector>
#include "GameLogic/Module/SpecialPowerModule.h"

// The names of the members are guessed.

//-------------------------------------------------------------------------------------------------
class ProductionSpeedBonusModuleData : public SpecialPowerModuleData
{
public:
	Int m_numberOfFrames;
	Real m_speedMultiplier;	///< the original writes it like this, too
	std::vector<AsciiString> m_types;	///< names of objects

	ProductionSpeedBonusModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: it recharges, but has no effect */
//-------------------------------------------------------------------------------------------------
class ProductionSpeedBonus : public SpecialPowerModule
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( ProductionSpeedBonus, "ProductionSpeedBonus" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( ProductionSpeedBonus, ProductionSpeedBonusModuleData )

public:

	ProductionSpeedBonus( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration
};

#endif // _PRODUCTIONSPEEDBONUS_H_
