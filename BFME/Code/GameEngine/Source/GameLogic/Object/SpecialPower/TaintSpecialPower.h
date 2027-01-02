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

// FILE: TaintSpecialPower.h //////////////////////////////////////////////////////////////////////
// Desc:   Taints a part of the map
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _TAINTSPECIALPOWER_H_
#define _TAINTSPECIALPOWER_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "GameLogic/Module/SpecialPowerModule.h"

// The names of the members are guessed.

class FXList;
class ObjectCreationList;

//-------------------------------------------------------------------------------------------------
class TaintSpecialPowerModuleData : public SpecialPowerModuleData
{
public:
	AsciiString m_taintObject;	///< name of an object
	Real m_taintRadius;
	const FXList* m_taintFX;
	const ObjectCreationList* m_taintOCL;

	TaintSpecialPowerModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: it recharges, but has no effect */
//-------------------------------------------------------------------------------------------------
class TaintSpecialPower : public SpecialPowerModule
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( TaintSpecialPower, "TaintSpecialPower" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( TaintSpecialPower, TaintSpecialPowerModuleData )

public:

	TaintSpecialPower( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration
};

#endif // _TAINTSPECIALPOWER_H_
