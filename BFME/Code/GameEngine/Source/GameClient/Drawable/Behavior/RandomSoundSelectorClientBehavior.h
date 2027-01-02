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

// FILE: RandomSoundSelectorClientBehavior.h //////////////////////////////////////////////////////
// Desc:   Other voices and sounds by chance, such as for a mixed group of peasants
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _RANDOMSOUNDSELECTORCLIENTBEHAVIOR_H_
#define _RANDOMSOUNDSELECTORCLIENTBEHAVIOR_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "Common/ThingTemplate.h"
#include "Common/Module.h"

// The names of the members are guessed.

//-------------------------------------------------------------------------------------------------
class RandomSoundSelectorClientBehaviorModuleData : public ModuleData
{
public:
	Real m_chance;
	Bool m_rerollOnEveryFrame;
	AudioArray m_audio;
	PerUnitSoundMap m_perUnitSounds;
	Int m_voicePriority;
	Bool m_hasVoicePriority;					///< otherwise that of the object counts

	RandomSoundSelectorClientBehaviorModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: drawables do not create it yet */
//-------------------------------------------------------------------------------------------------
class RandomSoundSelectorClientBehavior : public DrawableModule
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( RandomSoundSelectorClientBehavior, "RandomSoundSelectorClientBehavior" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( RandomSoundSelectorClientBehavior, RandomSoundSelectorClientBehaviorModuleData )

public:

	RandomSoundSelectorClientBehavior( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration

	static ModuleType getModuleType() { return MODULETYPE_CLIENT_BEHAVIOR; }
	static Int getInterfaceMask() { return MODULEINTERFACE_CLIENT_BEHAVIOR; }
};

#endif // _RANDOMSOUNDSELECTORCLIENTBEHAVIOR_H_
