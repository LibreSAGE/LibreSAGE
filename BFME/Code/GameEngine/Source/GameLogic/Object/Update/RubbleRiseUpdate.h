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

// FILE: RubbleRiseUpdate.h ///////////////////////////////////////////////////////////////////////
// Desc:   Lets the rubble of a building rise when the building collapses
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _RUBBLERISEUPDATE_H_
#define _RUBBLERISEUPDATE_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include <vector>
#include "GameLogic/Module/DieModule.h"
#include "GameLogic/Module/UpdateModule.h"

// The names of the members and types are guessed.

class FXList;
class ObjectCreationList;

//-------------------------------------------------------------------------------------------------
enum RubbleRisePhaseType
{
	RRPHASE_INITIAL = 0,
	RRPHASE_DELAY,
	RRPHASE_BURST,
	RRPHASE_FINAL,

	RR_PHASE_COUNT	// keep last
};

//-------------------------------------------------------------------------------------------------
class RubbleRiseUpdateModuleData : public UpdateModuleData
{
public:
	UnsignedInt m_minRubbleRiseDelay;
	UnsignedInt m_maxRubbleRiseDelay;
	UnsignedInt m_minBurstDelay;
	UnsignedInt m_maxBurstDelay;
	Real m_rubbleRiseDamping;
	Real m_rubbleHeight;
	Real m_maxShudder;
	Int m_bigBurstFrequency;
	std::vector<const ObjectCreationList*> m_ocls[RR_PHASE_COUNT];
	std::vector<const FXList*> m_fxLists[RR_PHASE_COUNT];
	DieMuxData m_dieMuxData;

	RubbleRiseUpdateModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: nothing rises. In the original it is a die module, too */
//-------------------------------------------------------------------------------------------------
class RubbleRiseUpdate : public UpdateModule
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( RubbleRiseUpdate, "RubbleRiseUpdate" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( RubbleRiseUpdate, RubbleRiseUpdateModuleData )

public:

	RubbleRiseUpdate( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration

	virtual UpdateSleepTime update();
};

#endif // _RUBBLERISEUPDATE_H_
