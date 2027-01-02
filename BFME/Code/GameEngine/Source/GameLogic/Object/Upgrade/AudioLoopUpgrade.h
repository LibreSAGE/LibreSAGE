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

// FILE: AudioLoopUpgrade.h ///////////////////////////////////////////////////////////////////////
// Desc:   Plays a sound in a loop, such as that of the construction of a wall upgrade
//         The name of the module comes from the original, that of this file is guessed.
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _AUDIOLOOPUPGRADE_H_
#define _AUDIOLOOPUPGRADE_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "GameLogic/Module/DieModule.h"
#include "GameLogic/Module/UpgradeModule.h"

// The names of the members are guessed.

//-------------------------------------------------------------------------------------------------
class AudioLoopUpgradeModuleData : public UpgradeModuleData
{
public:
	DynamicAudioEventRTS *m_sound;
	UnsignedInt m_killAfterFrames;			///< 0 for never
	Bool m_killOnDeath;
	DieMuxData m_dieMuxData;

	AudioLoopUpgradeModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: it plays nothing. In the original it is an update and a die module, too */
//-------------------------------------------------------------------------------------------------
class AudioLoopUpgrade : public UpgradeModule
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( AudioLoopUpgrade, "AudioLoopUpgrade" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( AudioLoopUpgrade, AudioLoopUpgradeModuleData )

public:

	AudioLoopUpgrade( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration

protected:

	virtual void upgradeImplementation( void );		///< Here's the actual work of Upgrading
	virtual Bool isSubObjectsUpgrade() { return false; }
};

#endif // _AUDIOLOOPUPGRADE_H_
