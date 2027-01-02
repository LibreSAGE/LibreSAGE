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

// FILE: AttributeModifierAuraUpdate.h ////////////////////////////////////////////////////////////
// Desc:   Gives an attribute modifier to the objects around an object, such as the leadership of a hero
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _ATTRIBUTEMODIFIERAURAUPDATE_H_
#define _ATTRIBUTEMODIFIERAURAUPDATE_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include <vector>
#include "GameLogic/Module/UpgradeModule.h"
#include "GameLogic/Module/UpdateModule.h"

// The names of the members are guessed.

class FXList;

//-------------------------------------------------------------------------------------------------
class AttributeModifierAuraUpdateModuleData : public UpdateModuleData
{
public:
	AsciiString m_bonusName;	///< name of a ModifierList
	UnsignedInt m_refreshDelay;
	Real m_range;
	Bool m_targetEnemy;
	Bool m_allowPowerWhenAttacking;
	std::vector<AsciiString> m_objectFilter;	///< the types of object it names, see ObjectFilter.cpp
	Bool m_startsActive;
	const FXList* m_antiFX;
	Bool m_affectGood;
	Bool m_affectEvil;
	Bool m_runWhileDead;
	Bool m_allowSelf;
	Int m_maxActiveRank;
	UnsignedInt m_requiredConditions;	///< a bit for each name
	UnsignedInt m_antiCategory;	///< a bit for each category of modifiers
	UpgradeMuxData m_upgradeMuxData;

	AttributeModifierAuraUpdateModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: nobody gets the modifier. In the original it is an upgrade module, too */
//-------------------------------------------------------------------------------------------------
class AttributeModifierAuraUpdate : public UpdateModule
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( AttributeModifierAuraUpdate, "AttributeModifierAuraUpdate" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( AttributeModifierAuraUpdate, AttributeModifierAuraUpdateModuleData )

public:

	AttributeModifierAuraUpdate( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration

	virtual UpdateSleepTime update();
};

#endif // _ATTRIBUTEMODIFIERAURAUPDATE_H_
