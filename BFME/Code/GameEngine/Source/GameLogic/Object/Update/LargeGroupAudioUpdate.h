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

// FILE: LargeGroupAudioUpdate.h //////////////////////////////////////////////////////////////////
// Desc:   Plays the sounds of a large group of units instead of those of each unit
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _LARGEGROUPAUDIOUPDATE_H_
#define _LARGEGROUPAUDIOUPDATE_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include <vector>
#include "GameLogic/Module/UpdateModule.h"

// The names of the members are guessed.

//-------------------------------------------------------------------------------------------------
class LargeGroupAudioUpdateModuleData : public UpdateModuleData
{
public:
	UnsignedInt m_timeBetweenUpdatesMin;
	UnsignedInt m_timeBetweenUpdatesVariation;
	UnsignedShort m_unitWeight;	///< how many units it counts for
	std::vector<AsciiString> m_keys;	///< kinds of groups it belongs to

	LargeGroupAudioUpdateModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: there are no sounds of groups */
//-------------------------------------------------------------------------------------------------
class LargeGroupAudioUpdate : public UpdateModule
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( LargeGroupAudioUpdate, "LargeGroupAudioUpdate" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( LargeGroupAudioUpdate, LargeGroupAudioUpdateModuleData )

public:

	LargeGroupAudioUpdate( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration

	virtual UpdateSleepTime update();
};

#endif // _LARGEGROUPAUDIOUPDATE_H_
