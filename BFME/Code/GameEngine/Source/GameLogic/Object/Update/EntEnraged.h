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

// FILE: EntEnraged.h /////////////////////////////////////////////////////////////////////////////
// Desc:   Makes an ent angry when others die
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _ENTENRAGED_H_
#define _ENTENRAGED_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include <vector>
#include "GameLogic/Module/UpdateModule.h"

// The names of the members are guessed.

class FXList;

//-------------------------------------------------------------------------------------------------
class EntEnragedUpdateModuleData : public UpdateModuleData
{
public:
	UnsignedInt m_scanDelayTime;
	UnsignedInt m_enragedTime;
	UnsignedInt m_timeUntilCanRageAgain;
	Real m_scanDistance;
	std::vector<AsciiString> m_hatedObjectFilter;	///< the types of object it names, see ObjectFilter.cpp
	std::vector<AsciiString> m_friendlyDeadFilter;	///< the types of object it names, see ObjectFilter.cpp
	UnsignedInt m_enragedTransitionTime;
	const FXList* m_enragedTransitionFX;
	const FXList* m_enragedOnBuffFX;
	const FXList* m_enragedOffBuffFX;

	EntEnragedUpdateModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: it stays calm */
//-------------------------------------------------------------------------------------------------
class EntEnragedUpdate : public UpdateModule
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( EntEnragedUpdate, "EntEnragedUpdate" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( EntEnragedUpdate, EntEnragedUpdateModuleData )

public:

	EntEnragedUpdate( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration

	virtual UpdateSleepTime update();
};

#endif // _ENTENRAGED_H_
