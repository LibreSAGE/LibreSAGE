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

// FILE: PorcupineFormationBodyModule.h ///////////////////////////////////////////////////////////
// Desc:   The body of a pikeman, whose formation hurts those who attack or trample it
//         The name of the module comes from the original, that of this file is guessed.
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _PORCUPINEFORMATIONBODYMODULE_H_
#define _PORCUPINEFORMATIONBODYMODULE_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "GameLogic/Module/ActiveBody.h"

// The names of the members are guessed.

class WeaponTemplate;

//-------------------------------------------------------------------------------------------------
class PorcupineFormationBodyModuleModuleData : public ActiveBodyModuleData
{
public:
	const WeaponTemplate* m_damageWeaponTemplate;
	const WeaponTemplate* m_crushDamageWeaponTemplate;

	PorcupineFormationBodyModuleModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: nobody gets hurt */
//-------------------------------------------------------------------------------------------------
class PorcupineFormationBodyModule : public ActiveBody
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( PorcupineFormationBodyModule, "PorcupineFormationBodyModule" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( PorcupineFormationBodyModule, PorcupineFormationBodyModuleModuleData )

public:

	PorcupineFormationBodyModule( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration
};

#endif // _PORCUPINEFORMATIONBODYMODULE_H_
