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

// FILE: BaseUpgrade.h ////////////////////////////////////////////////////////////////////////////
// Desc:   Places a building at one of the spots of a base
//         The name of the module comes from the original, that of this file is guessed.
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _BASEUPGRADE_H_
#define _BASEUPGRADE_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "GameLogic/Module/UpgradeModule.h"

// The names of the members are guessed.

//-------------------------------------------------------------------------------------------------
class BaseUpgradeModuleData : public UpgradeModuleData
{
public:
	AsciiString m_buildingTemplateName;
	AsciiString m_placementPrefix;	///< start of the name of the spot
	Int m_placementIndex;

	BaseUpgradeModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: nothing gets placed */
//-------------------------------------------------------------------------------------------------
class BaseUpgrade : public UpgradeModule
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( BaseUpgrade, "BaseUpgrade" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( BaseUpgrade, BaseUpgradeModuleData )

public:

	BaseUpgrade( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration

protected:

	virtual void upgradeImplementation( void );		///< Here's the actual work of Upgrading
	virtual Bool isSubObjectsUpgrade() { return false; }
};

#endif // _BASEUPGRADE_H_
