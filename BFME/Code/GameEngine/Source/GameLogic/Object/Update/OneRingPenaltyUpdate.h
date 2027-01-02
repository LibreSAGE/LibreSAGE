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

// FILE: OneRingPenaltyUpdate.h ///////////////////////////////////////////////////////////////////
// Desc:   Calls a Nazgul when somebody wears the One Ring for too long
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _ONERINGPENALTYUPDATE_H_
#define _ONERINGPENALTYUPDATE_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "GameLogic/Module/UpdateModule.h"

// The names of the members are guessed.

//-------------------------------------------------------------------------------------------------
class OneRingPenaltyUpdateModuleData : public UpdateModuleData
{
public:
	AsciiString m_specialObjectName;
	UnsignedInt m_ringTimeBeforeSpawning;
	UnsignedInt m_timeSpentRoamingAround;
	UnsignedInt m_timeRingPowerSuppressed;
	Real m_startingDistanceFromMe;
	UnsignedInt m_timeFrozenFromPenalty;
	DynamicAudioEventRTS* m_discoveredSound;

	OneRingPenaltyUpdateModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: nobody comes. In the original it is a die module, too */
//-------------------------------------------------------------------------------------------------
class OneRingPenaltyUpdate : public UpdateModule
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( OneRingPenaltyUpdate, "OneRingPenaltyUpdate" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( OneRingPenaltyUpdate, OneRingPenaltyUpdateModuleData )

public:

	OneRingPenaltyUpdate( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration

	virtual UpdateSleepTime update();
};

#endif // _ONERINGPENALTYUPDATE_H_
