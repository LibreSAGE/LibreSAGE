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

// FILE: FreeLifeBody.h ///////////////////////////////////////////////////////////////////////////
// Desc:   A body that gets back a part of its health once instead of dying
//         The name of the module comes from the original, that of this file is guessed.
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _FREELIFEBODY_H_
#define _FREELIFEBODY_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "GameLogic/Module/UpgradeModule.h"
#include "GameLogic/Object/Body/RespawnBody.h"

// The names of the members are guessed.

class UpgradeTemplate;

//-------------------------------------------------------------------------------------------------
class FreeLifeBodyModuleData : public RespawnBodyModuleData
{
public:
	Real m_healthPercent;
	UnsignedInt m_frames;
	Bool m_invincible;
	AnimAndDuration m_animAndDuration;
	const UpgradeTemplate* m_prerequisiteUpgrade;

	FreeLifeBodyModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: it dies like an ActiveBody */
//-------------------------------------------------------------------------------------------------
class FreeLifeBody : public RespawnBody
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( FreeLifeBody, "FreeLifeBody" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( FreeLifeBody, FreeLifeBodyModuleData )

public:

	FreeLifeBody( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration
};

#endif // _FREELIFEBODY_H_
