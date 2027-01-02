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

// FILE: RespawnUpdate.h //////////////////////////////////////////////////////////////////////////
// Desc:   Brings a hero back after his death
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _RESPAWNUPDATE_H_
#define _RESPAWNUPDATE_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include <vector>
#include "Common/ModelState.h"
#include "GameLogic/Module/UpdateModule.h"

// The names of the members and types are guessed.

class FXList;

//-------------------------------------------------------------------------------------------------
struct RespawnRule
{
	UnsignedInt m_level;		///< 0 for the rules of all other levels
	Bool m_autoSpawn;
	UnsignedInt m_cost;
	Int m_time;							///< in ms
	Real m_health;					///< part of the full health
};

//-------------------------------------------------------------------------------------------------
class RespawnUpdateModuleData : public UpdateModuleData
{
public:
	ModelConditionFlags m_deathAnim;
	const FXList* m_deathFX;
	UnsignedInt m_deathAnimationTime;
	ModelConditionFlags m_initialSpawnAnim;
	const FXList* m_initialSpawnFX;
	UnsignedInt m_initialSpawnAnimationTime;
	ModelConditionFlags m_respawnAnim;
	const FXList* m_respawnFX;
	UnsignedInt m_respawnAnimationTime;
	std::vector<AsciiString> m_autoRespawnAtObjectFilter;	///< the types of object it names, see ObjectFilter.cpp
	AsciiString m_buttonImage;
	AsciiString m_respawnAsTemplate;
	std::vector<RespawnRule> m_respawnRules;	///< the first one is that of RespawnRules

	RespawnUpdateModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: nobody comes back */
//-------------------------------------------------------------------------------------------------
class RespawnUpdate : public UpdateModule
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( RespawnUpdate, "RespawnUpdate" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( RespawnUpdate, RespawnUpdateModuleData )

public:

	RespawnUpdate( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration

	virtual UpdateSleepTime update();
};

#endif // _RESPAWNUPDATE_H_
