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

// FILE: UpgradeSoundSelectorClientBehavior.h /////////////////////////////////////////////////////
// Desc:   Other voices and sounds for an object with certain upgrades
//         The name of the module comes from the original, that of this file is guessed.
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _UPGRADESOUNDSELECTORCLIENTBEHAVIOR_H_
#define _UPGRADESOUNDSELECTORCLIENTBEHAVIOR_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include <vector>
#include "Common/ThingTemplate.h"
#include "Common/Module.h"

// The names of the members and types are guessed.

//-------------------------------------------------------------------------------------------------
/// The sounds for some upgrades
struct SoundUpgrade
{
	std::vector<AsciiString> m_requiredUpgradeNames;		///< needs all of them
	std::vector<AsciiString> m_excludedUpgradeNames;		///< may not have any of them
	AudioArray m_audio;
	PerUnitSoundMap m_perUnitSounds;
	Int m_voicePriority;
	Bool m_hasVoicePriority;					///< otherwise that of the object counts

	SoundUpgrade() : m_voicePriority( 0 ), m_hasVoicePriority( FALSE ) { }
};

//-------------------------------------------------------------------------------------------------
class UpgradeSoundSelectorClientBehaviorModuleData : public ModuleData
{
public:
	std::vector<SoundUpgrade> m_soundUpgrades;

	UpgradeSoundSelectorClientBehaviorModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );

private:
	static void parseSoundUpgrade( INI *ini, void *instance, void *store, const void *userData );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: drawables do not create it yet */
//-------------------------------------------------------------------------------------------------
class UpgradeSoundSelectorClientBehavior : public DrawableModule
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( UpgradeSoundSelectorClientBehavior, "UpgradeSoundSelectorClientBehavior" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( UpgradeSoundSelectorClientBehavior, UpgradeSoundSelectorClientBehaviorModuleData )

public:

	UpgradeSoundSelectorClientBehavior( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration

	static ModuleType getModuleType() { return MODULETYPE_CLIENT_BEHAVIOR; }
	static Int getInterfaceMask() { return MODULEINTERFACE_CLIENT_BEHAVIOR; }
};

#endif // _UPGRADESOUNDSELECTORCLIENTBEHAVIOR_H_
