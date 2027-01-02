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

// FILE: SiegeDeploySpecialPower.h ////////////////////////////////////////////////////////////////
// Desc:   Puts a siege tower or a ladder against a wall
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _SIEGEDEPLOYSPECIALPOWER_H_
#define _SIEGEDEPLOYSPECIALPOWER_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "GameLogic/Module/SpecialPowerUpdateModule.h"

// The names of the members are guessed.

//-------------------------------------------------------------------------------------------------
class SiegeDeploySpecialPowerModuleData : public SpecialPowerUpdateModuleData
{
public:
	UnsignedInt m_lowerDelay;
	UnsignedInt m_raiseDelay;
	Bool m_evacuatePassengersOnDeploy;
	Bool m_evacuateCrewOnDeploy;
	Bool m_skipAdjustPosition;
	Real m_wallSearchDistance;
	Real m_awayFromWallWaitDist;

	SiegeDeploySpecialPowerModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: it does nothing. In the original it is a special power module, too */
//-------------------------------------------------------------------------------------------------
class SiegeDeploySpecialPower : public UpdateModule
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( SiegeDeploySpecialPower, "SiegeDeploySpecialPower" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( SiegeDeploySpecialPower, SiegeDeploySpecialPowerModuleData )

public:

	SiegeDeploySpecialPower( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration

	virtual UpdateSleepTime update();
};

#endif // _SIEGEDEPLOYSPECIALPOWER_H_
