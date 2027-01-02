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

// FILE: RefundDie.h //////////////////////////////////////////////////////////////////////////////
// Desc:   Gives back a part of the cost when an object dies
//         The name of the module comes from the original, that of this file is guessed.
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _REFUNDDIE_H_
#define _REFUNDDIE_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include <vector>
#include "GameLogic/Module/DieModule.h"

// The names of the members are guessed.

class UpgradeTemplate;

//-------------------------------------------------------------------------------------------------
class RefundDieModuleData : public DieModuleData
{
public:
	const UpgradeTemplate* m_upgradeRequired;
	std::vector<AsciiString> m_buildingRequired;	///< the types of object it names, see ObjectFilter.cpp
	Real m_refundPercent;

	RefundDieModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: nothing is given back */
//-------------------------------------------------------------------------------------------------
class RefundDie : public DieModule
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( RefundDie, "RefundDie" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( RefundDie, RefundDieModuleData )

public:

	RefundDie( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration

	virtual void onDie( const DamageInfo *damageInfo );
};

#endif // _REFUNDDIE_H_
