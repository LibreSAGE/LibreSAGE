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

// FILE: LargeGroupBonusUpdate.h //////////////////////////////////////////////////////////////////
// Desc:   Gives a modifier to a large group of the same units
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _LARGEGROUPBONUSUPDATE_H_
#define _LARGEGROUPBONUSUPDATE_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include <vector>
#include "GameLogic/Module/UpdateModule.h"

// The names of the members are guessed.

//-------------------------------------------------------------------------------------------------
class LargeGroupBonusUpdateModuleData : public UpdateModuleData
{
public:
	UnsignedInt m_updateRate;
	std::vector<AsciiString> m_hordeMemberFilter;	///< the types of object it names, see ObjectFilter.cpp
	Int m_count;
	Real m_radius;
	Real m_rubOffRadius;
	Bool m_alliesOnly;
	std::vector<AsciiString> m_flagSubObjectNames;
	AsciiString m_attributeModifier;	///< name of a ModifierList

	LargeGroupBonusUpdateModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: nobody gets the modifier */
//-------------------------------------------------------------------------------------------------
class LargeGroupBonusUpdate : public UpdateModule
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( LargeGroupBonusUpdate, "LargeGroupBonusUpdate" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( LargeGroupBonusUpdate, LargeGroupBonusUpdateModuleData )

public:

	LargeGroupBonusUpdate( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration

	virtual UpdateSleepTime update();
};

#endif // _LARGEGROUPBONUSUPDATE_H_
