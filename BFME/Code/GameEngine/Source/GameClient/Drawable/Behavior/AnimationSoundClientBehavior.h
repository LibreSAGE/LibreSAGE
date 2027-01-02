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

// FILE: AnimationSoundClientBehavior.h ///////////////////////////////////////////////////////////
// Desc:   Plays sounds at certain frames of the animations of an object, such as footsteps
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _ANIMATIONSOUNDCLIENTBEHAVIOR_H_
#define _ANIMATIONSOUNDCLIENTBEHAVIOR_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include <vector>
#include "Common/ModelState.h"
#include "Common/Module.h"

// The names of the members and types are guessed.

//-------------------------------------------------------------------------------------------------
/// A sound at one frame of an animation
struct AnimationSound
{
	AsciiString soundName;
	AsciiString animationName;
	Real frame;
	ModelConditionFlags requiredConditions;
	ModelConditionFlags excludedConditions;
};

//-------------------------------------------------------------------------------------------------
class AnimationSoundClientBehaviorModuleData : public ModuleData
{
public:
	std::vector<AnimationSound> m_animationSounds;
	Real m_maxUpdateRangeCap;					///< farther away it plays nothing


	AnimationSoundClientBehaviorModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );

private:
	static void parseAnimationSound( INI *ini, void *instance, void *store, const void *userData );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: drawables do not create it yet */
//-------------------------------------------------------------------------------------------------
class AnimationSoundClientBehavior : public DrawableModule
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( AnimationSoundClientBehavior, "AnimationSoundClientBehavior" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( AnimationSoundClientBehavior, AnimationSoundClientBehaviorModuleData )

public:

	AnimationSoundClientBehavior( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration

	static ModuleType getModuleType() { return MODULETYPE_CLIENT_BEHAVIOR; }
	static Int getInterfaceMask() { return MODULEINTERFACE_CLIENT_BEHAVIOR; }
};

#endif // _ANIMATIONSOUNDCLIENTBEHAVIOR_H_
