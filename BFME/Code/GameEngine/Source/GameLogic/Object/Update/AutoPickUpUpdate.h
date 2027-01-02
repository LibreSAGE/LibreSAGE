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

// FILE: AutoPickUpUpdate.h ///////////////////////////////////////////////////////////////////////
// Desc:   Lets a unit pick up things, or eat others, such as a troll with an orc
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _AUTOPICKUPUPDATE_H_
#define _AUTOPICKUPUPDATE_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include <vector>
#include "GameLogic/Module/UpdateModule.h"

// The names of the members and types are guessed.

//-------------------------------------------------------------------------------------------------
struct EatObjectEntry
{
	Real m_myHealth;				///< part of the full health
	Real m_targetHealth;
	std::vector<AsciiString> m_filter;	///< the types of object it names, see ObjectFilter.cpp
};

//-------------------------------------------------------------------------------------------------
class AutoPickUpUpdateModuleData : public UpdateModuleData
{
public:
	UnsignedInt m_scanDelayTime;
	KindOfMaskType m_pickUpKindOf;
	Real m_scanDistance;
	Bool m_bored;
	std::vector<AsciiString> m_boredFilter;	///< the types of object it names, see ObjectFilter.cpp
	Bool m_autoThrowObject;
	Bool m_runFromButton;
	Int m_runFromButtonNumber;
	Bool m_canScanWhileAttackingOrMoving;
	std::vector<EatObjectEntry> m_eatObjectEntries;

	AutoPickUpUpdateModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: it picks up nothing */
//-------------------------------------------------------------------------------------------------
class AutoPickUpUpdate : public UpdateModule
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( AutoPickUpUpdate, "AutoPickUpUpdate" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( AutoPickUpUpdate, AutoPickUpUpdateModuleData )

public:

	AutoPickUpUpdate( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration

	virtual UpdateSleepTime update();
};

#endif // _AUTOPICKUPUPDATE_H_
