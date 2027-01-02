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

// FILE: DetachableRiderUpdate.h //////////////////////////////////////////////////////////////////
// Desc:   A rider and a mount that can die separately
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _DETACHABLERIDERUPDATE_H_
#define _DETACHABLERIDERUPDATE_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include <vector>
#include "GameLogic/WeaponSet.h"
#include "GameLogic/Module/UpdateModule.h"

// The names of the members and types are guessed.

class ObjectCreationList;

//-------------------------------------------------------------------------------------------------
struct RiderDeathEntry
{
	Int m_modelCondition;		///< ModelConditionFlagType
	UnsignedInt m_time;
	const ObjectCreationList* m_riderOCL;
};

//-------------------------------------------------------------------------------------------------
class DetachableRiderUpdateModuleData : public UpdateModuleData
{
public:
	std::vector<AsciiString> m_riderSubObjects;
	Bool m_riderlessHordeFlees;
	Bool m_removeRiderlessFromHorde;
	WeaponSlotType m_riderlessWeaponSlot;
	std::vector<RiderDeathEntry> m_deathEntries;

	DetachableRiderUpdateModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: both die together */
//-------------------------------------------------------------------------------------------------
class DetachableRiderUpdate : public UpdateModule
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( DetachableRiderUpdate, "DetachableRiderUpdate" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( DetachableRiderUpdate, DetachableRiderUpdateModuleData )

public:

	DetachableRiderUpdate( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration

	virtual UpdateSleepTime update();
};

#endif // _DETACHABLERIDERUPDATE_H_
