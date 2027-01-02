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

// FILE: LevelUpUpgrade.h /////////////////////////////////////////////////////////////////////////
// Desc:   Raises the experience level of an object, such as with basic training
//         The name of the module comes from the original, that of this file is guessed.
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _LEVELUPUPGRADE_H_
#define _LEVELUPUPGRADE_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "GameLogic/Module/UpgradeModule.h"

// The names of the members are guessed.

//-------------------------------------------------------------------------------------------------
class LevelUpUpgradeModuleData : public UpgradeModuleData
{
public:
	Int m_levelsToGain;
	Int m_levelCap;						///< never gets above this level

	LevelUpUpgradeModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: the level stays as it is */
//-------------------------------------------------------------------------------------------------
class LevelUpUpgrade : public UpgradeModule
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( LevelUpUpgrade, "LevelUpUpgrade" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( LevelUpUpgrade, LevelUpUpgradeModuleData )

public:

	LevelUpUpgrade( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration

protected:

	virtual void upgradeImplementation( void );		///< Here's the actual work of Upgrading
	virtual Bool isSubObjectsUpgrade() { return false; }
};

#endif // _LEVELUPUPGRADE_H_
