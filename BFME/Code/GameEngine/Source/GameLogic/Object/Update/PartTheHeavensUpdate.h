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

// FILE: PartTheHeavensUpdate.h ///////////////////////////////////////////////////////////////////
// Desc:   Lets a beam of light break through the clouds
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _PARTTHEHEAVENSUPDATE_H_
#define _PARTTHEHEAVENSUPDATE_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include <vector>
#include "GameLogic/Module/UpdateModule.h"

// The names of the members and types are guessed.

//-------------------------------------------------------------------------------------------------
struct FCurveKey
{
	Real m_time;
	Real m_value;
	Real m_in;							///< slope on both sides of the key
	Real m_out;
};

/** A value that changes with the time. The name of the type comes from the INI files. */
struct FCurve
{
	Int m_inPadding;				///< what comes before the first key, one of TheFCurvePaddingNames
	Int m_outPadding;				///< what comes after the last key
	std::vector<FCurveKey> m_keys;

	FCurve() : m_inPadding( 0 ), m_outPadding( 0 ) { }
};

//-------------------------------------------------------------------------------------------------
class PartTheHeavensUpdateModuleData : public UpdateModuleData
{
public:
	AsciiString m_texture;
	Color m_color;
	FCurve m_radius;
	FCurve m_opacity;
	FCurve m_angle;

	PartTheHeavensUpdateModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: there is no light */
//-------------------------------------------------------------------------------------------------
class PartTheHeavensUpdate : public UpdateModule
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( PartTheHeavensUpdate, "PartTheHeavensUpdate" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( PartTheHeavensUpdate, PartTheHeavensUpdateModuleData )

public:

	PartTheHeavensUpdate( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration

	virtual UpdateSleepTime update();
};

#endif // _PARTTHEHEAVENSUPDATE_H_
