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

// FILE: RousingSpeechUpdate.h ////////////////////////////////////////////////////////////////////
// Desc:   Encourages the units around a hero with a speech
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _ROUSINGSPEECHUPDATE_H_
#define _ROUSINGSPEECHUPDATE_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include <vector>
#include "GameLogic/Module/SpecialAbilityUpdate.h"

// The names of the members are guessed.

class FXList;

//-------------------------------------------------------------------------------------------------
class RousingSpeechUpdateModuleData : public SpecialAbilityUpdateModuleData
{
public:
	Real m_bonusRadius;
	UnsignedInt m_speechDuration;
	UnsignedInt m_updateInterval;
	const FXList* m_leaderFX;
	const FXList* m_followerFX;
	Bool m_createWave;
	Real m_waveWidth;
	std::vector<AsciiString> m_modifierNames;	///< names of ModifierLists
	Bool m_levelUp;
	std::vector<AsciiString> m_objectFilter;	///< the types of object it names, see ObjectFilter.cpp

	RousingSpeechUpdateModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: it behaves like a SpecialAbilityUpdate */
//-------------------------------------------------------------------------------------------------
class RousingSpeechUpdate : public SpecialAbilityUpdate
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( RousingSpeechUpdate, "RousingSpeechUpdate" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( RousingSpeechUpdate, RousingSpeechUpdateModuleData )

public:

	RousingSpeechUpdate( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration
};

#endif // _ROUSINGSPEECHUPDATE_H_
