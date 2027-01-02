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

// FILE: CloudBreakSpecialPower.h /////////////////////////////////////////////////////////////////
// Desc:   Breaks up the clouds and lets sunbeams shine on the map
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _CLOUDBREAKSPECIALPOWER_H_
#define _CLOUDBREAKSPECIALPOWER_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "GameLogic/Module/SpecialPowerModule.h"

// The names of the members are guessed.

class FXList;

//-------------------------------------------------------------------------------------------------
class CloudBreakSpecialPowerModuleData : public SpecialPowerModuleData
{
public:
	Real m_cloudBreakRadius;
	const FXList* m_cloudBreakFX;
	AsciiString m_sunbeamObject;	///< name of an object
	Real m_objectSpacing;	///< between the sunbeams

	CloudBreakSpecialPowerModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: it recharges, but has no effect */
//-------------------------------------------------------------------------------------------------
class CloudBreakSpecialPower : public SpecialPowerModule
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( CloudBreakSpecialPower, "CloudBreakSpecialPower" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( CloudBreakSpecialPower, CloudBreakSpecialPowerModuleData )

public:

	CloudBreakSpecialPower( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration
};

#endif // _CLOUDBREAKSPECIALPOWER_H_
