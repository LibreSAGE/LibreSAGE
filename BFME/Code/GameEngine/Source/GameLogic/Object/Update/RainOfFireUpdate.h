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

// FILE: RainOfFireUpdate.h ///////////////////////////////////////////////////////////////////////
// Desc:   Lets fire fall from a dark sky
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _RAINOFFIREUPDATE_H_
#define _RAINOFFIREUPDATE_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "GameLogic/Module/UpdateModule.h"

// The names of the members are guessed.

//-------------------------------------------------------------------------------------------------
class RainOfFireUpdateModuleData : public UpdateModuleData
{
public:
	UnsignedInt m_startRainTime;
	UnsignedInt m_darknessFadeTime;
	Real m_rainEmitterHeight;
	Real m_darknessLevel;
	Real m_jitterRadius;
	Real m_damagePerSecondMin;
	Real m_damagePerSecondMax;
	Real m_damagePerSecondRampupTime;
	Coord2D m_rainOffset;

	RainOfFireUpdateModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: there is no rain */
//-------------------------------------------------------------------------------------------------
class RainOfFireUpdate : public UpdateModule
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( RainOfFireUpdate, "RainOfFireUpdate" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( RainOfFireUpdate, RainOfFireUpdateModuleData )

public:

	RainOfFireUpdate( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration

	virtual UpdateSleepTime update();
};

#endif // _RAINOFFIREUPDATE_H_
