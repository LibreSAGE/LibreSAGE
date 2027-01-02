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

// FILE: GiveUpgradeUpdate.h //////////////////////////////////////////////////////////////////////
// Desc:   Lets a unit, such as a porter, bring an upgrade to another one
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _GIVEUPGRADEUPDATE_H_
#define _GIVEUPGRADEUPDATE_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "GameLogic/Module/SpecialAbilityUpdate.h"

// The names of the members are guessed.

class FXList;

//-------------------------------------------------------------------------------------------------
class GiveUpgradeUpdateModuleData : public SpecialAbilityUpdateModuleData
{
public:
	const FXList* m_giveUpgradeEffect;
	AudioEventRTS m_giveUpgradeSound;
	const FXList* m_spawnOutFX;	///< when it disappears after the delivery
	Real m_fadeOutSpeed;
	Bool m_deliverUpgrade;

	GiveUpgradeUpdateModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: it behaves like a SpecialAbilityUpdate */
//-------------------------------------------------------------------------------------------------
class GiveUpgradeUpdate : public SpecialAbilityUpdate
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( GiveUpgradeUpdate, "GiveUpgradeUpdate" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( GiveUpgradeUpdate, GiveUpgradeUpdateModuleData )

public:

	GiveUpgradeUpdate( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration
};

#endif // _GIVEUPGRADEUPDATE_H_
