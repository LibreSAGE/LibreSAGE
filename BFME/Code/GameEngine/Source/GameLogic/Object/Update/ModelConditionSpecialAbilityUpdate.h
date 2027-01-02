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

// FILE: ModelConditionSpecialAbilityUpdate.h /////////////////////////////////////////////////////
// Desc:   Plays an animation, such as blowing a horn, and may frighten others
//         The name of the module comes from the original, that of this file is guessed.
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _MODELCONDITIONSPECIALABILITYUPDATE_H_
#define _MODELCONDITIONSPECIALABILITYUPDATE_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "GameLogic/Module/SpecialAbilityUpdate.h"

// The names of the members are guessed.

//-------------------------------------------------------------------------------------------------
class ModelConditionSpecialAbilityUpdateModuleData : public SpecialAbilityUpdateModuleData
{
public:
	Int m_whichSpecialPower;	///< chooses the animation
	Bool m_generateTerror;
	Bool m_generateUncontrollableFear;
	Real m_emotionPulseRadius;

	ModelConditionSpecialAbilityUpdateModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: it behaves like a SpecialAbilityUpdate */
//-------------------------------------------------------------------------------------------------
class ModelConditionSpecialAbilityUpdate : public SpecialAbilityUpdate
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( ModelConditionSpecialAbilityUpdate, "ModelConditionSpecialAbilityUpdate" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( ModelConditionSpecialAbilityUpdate, ModelConditionSpecialAbilityUpdateModuleData )

public:

	ModelConditionSpecialAbilityUpdate( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration
};

#endif // _MODELCONDITIONSPECIALABILITYUPDATE_H_
