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

// FILE: PassiveAreaEffectBehavior.h //////////////////////////////////////////////////////////////
// Desc:   Heals the objects around an object or gives them a modifier, such as a statue
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _PASSIVEAREAEFFECTBEHAVIOR_H_
#define _PASSIVEAREAEFFECTBEHAVIOR_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include <vector>
#include "GameLogic/Module/UpdateModule.h"

// The names of the members are guessed.

//-------------------------------------------------------------------------------------------------
class PassiveAreaEffectBehaviorModuleData : public UpdateModuleData
{
public:
	Real m_effectRadius;
	UnsignedInt m_pingDelay;
	Real m_healPercentPerSecond;
	std::vector<AsciiString> m_modifierNames;	///< names of ModifierLists
	std::vector<AsciiString> m_allowFilter;	///< the types of object it names, see ObjectFilter.cpp

	PassiveAreaEffectBehaviorModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: nobody is healed */
//-------------------------------------------------------------------------------------------------
class PassiveAreaEffectBehavior : public UpdateModule
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( PassiveAreaEffectBehavior, "PassiveAreaEffectBehavior" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( PassiveAreaEffectBehavior, PassiveAreaEffectBehaviorModuleData )

public:

	PassiveAreaEffectBehavior( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration

	virtual UpdateSleepTime update();
};

#endif // _PASSIVEAREAEFFECTBEHAVIOR_H_
