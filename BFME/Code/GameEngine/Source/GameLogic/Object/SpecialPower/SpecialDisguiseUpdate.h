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

// FILE: SpecialDisguiseUpdate.h //////////////////////////////////////////////////////////////////
// Desc:   Disguises a hero as another object
//         The name of the module comes from the original, that of this file is guessed.
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _SPECIALDISGUISEUPDATE_H_
#define _SPECIALDISGUISEUPDATE_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "GameLogic/Module/SpecialAbilityUpdate.h"

// The names of the members are guessed.

class FXList;

//-------------------------------------------------------------------------------------------------
class SpecialDisguiseUpdateModuleData : public SpecialAbilityUpdateModuleData
{
public:
	Real m_opacityTarget;
	Bool m_triggerInstantlyOnCreate;
	AsciiString m_disguiseAsTemplate;	///< name of an object
	AsciiString m_disguisedAsTemplateEnemyPerspective;	///< name of an object, which the enemies see
	const FXList* m_disguiseFX;
	Bool m_forceMountedWhenDisguising;

	SpecialDisguiseUpdateModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: it behaves like a SpecialAbilityUpdate. In the original it is a create module, too */
//-------------------------------------------------------------------------------------------------
class SpecialDisguiseUpdate : public SpecialAbilityUpdate
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( SpecialDisguiseUpdate, "SpecialDisguiseUpdate" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( SpecialDisguiseUpdate, SpecialDisguiseUpdateModuleData )

public:

	SpecialDisguiseUpdate( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration
};

#endif // _SPECIALDISGUISEUPDATE_H_
