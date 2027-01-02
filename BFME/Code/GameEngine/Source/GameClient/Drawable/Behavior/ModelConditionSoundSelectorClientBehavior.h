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

// FILE: ModelConditionSoundSelectorClientBehavior.h //////////////////////////////////////////////
// Desc:   Other voices and sounds while an object has certain model conditions, such as a hero on a horse
//         The name of the module comes from the original, that of this file is guessed.
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _MODELCONDITIONSOUNDSELECTORCLIENTBEHAVIOR_H_
#define _MODELCONDITIONSOUNDSELECTORCLIENTBEHAVIOR_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include <vector>
#include "Common/ModelState.h"
#include "Common/ThingTemplate.h"
#include "Common/Module.h"

// The names of the members and types are guessed.

//-------------------------------------------------------------------------------------------------
/// The sounds for some model conditions
struct SoundState
{
	ModelConditionFlags m_conditions;
	AudioArray m_audio;
	PerUnitSoundMap m_perUnitSounds;
	Int m_voicePriority;
	Bool m_hasVoicePriority;					///< otherwise that of the object counts

	SoundState() : m_voicePriority( 0 ), m_hasVoicePriority( FALSE ) { }
};

//-------------------------------------------------------------------------------------------------
class ModelConditionSoundSelectorClientBehaviorModuleData : public ModuleData
{
public:
	std::vector<SoundState> m_soundStates;

	ModelConditionSoundSelectorClientBehaviorModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );

private:
	static void parseSoundState( INI *ini, void *instance, void *store, const void *userData );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: drawables do not create it yet */
//-------------------------------------------------------------------------------------------------
class ModelConditionSoundSelectorClientBehavior : public DrawableModule
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( ModelConditionSoundSelectorClientBehavior, "ModelConditionSoundSelectorClientBehavior" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( ModelConditionSoundSelectorClientBehavior, ModelConditionSoundSelectorClientBehaviorModuleData )

public:

	ModelConditionSoundSelectorClientBehavior( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration

	static ModuleType getModuleType() { return MODULETYPE_CLIENT_BEHAVIOR; }
	static Int getInterfaceMask() { return MODULEINTERFACE_CLIENT_BEHAVIOR; }
};

#endif // _MODELCONDITIONSOUNDSELECTORCLIENTBEHAVIOR_H_
