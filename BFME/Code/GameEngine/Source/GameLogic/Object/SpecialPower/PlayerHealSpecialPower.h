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

// FILE: PlayerHealSpecialPower.h /////////////////////////////////////////////////////////////////
// Desc:   Heals the units in an area
//         The name of the module comes from the original, that of this file is guessed.
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _PLAYERHEALSPECIALPOWER_H_
#define _PLAYERHEALSPECIALPOWER_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "GameLogic/Module/SpecialPowerModule.h"

// The names of the members are guessed.

class FXList;
class ObjectCreationList;

//-------------------------------------------------------------------------------------------------
class PlayerHealSpecialPowerModuleData : public SpecialPowerModuleData
{
public:
	Real m_healAmount;
	KindOfMaskType m_healAffects;
	Real m_healRadius;
	const FXList* m_healFX;
	const ObjectCreationList* m_healOCL;

	PlayerHealSpecialPowerModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: it recharges, but has no effect */
//-------------------------------------------------------------------------------------------------
class PlayerHealSpecialPower : public SpecialPowerModule
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( PlayerHealSpecialPower, "PlayerHealSpecialPower" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( PlayerHealSpecialPower, PlayerHealSpecialPowerModuleData )

public:

	PlayerHealSpecialPower( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration
};

#endif // _PLAYERHEALSPECIALPOWER_H_
