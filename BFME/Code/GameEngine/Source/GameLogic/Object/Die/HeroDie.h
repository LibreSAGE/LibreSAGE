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

// FILE: HeroDie.h ////////////////////////////////////////////////////////////////////////////////
// Desc:   Belongs to a special power that a hero has until he dies
//         The name of the module comes from the original, that of this file is guessed.
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _HERODIE_H_
#define _HERODIE_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "GameLogic/Module/DieModule.h"

// The names of the members are guessed.

class SpecialPowerTemplate;

//-------------------------------------------------------------------------------------------------
class HeroDieModuleData : public DieModuleData
{
public:
	const SpecialPowerTemplate* m_specialPowerTemplate;

	HeroDieModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: it does nothing when the object dies */
//-------------------------------------------------------------------------------------------------
class HeroDie : public DieModule
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( HeroDie, "HeroDie" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( HeroDie, HeroDieModuleData )

public:

	HeroDie( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration

	virtual void onDie( const DamageInfo *damageInfo );
};

#endif // _HERODIE_H_
