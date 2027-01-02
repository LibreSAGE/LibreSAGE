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

// FILE: DelayedDeathBody.h ///////////////////////////////////////////////////////////////////////
// Desc:   A body that dies some time after its health is gone, such as that of a Mumakil
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _DELAYEDDEATHBODY_H_
#define _DELAYEDDEATHBODY_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "GameLogic/Object/Body/RespawnBody.h"

// The names of the members are guessed.

class FXList;
class UpgradeTemplate;

//-------------------------------------------------------------------------------------------------
class DelayedDeathBodyModuleData : public RespawnBodyModuleData
{
public:
	UnsignedInt m_delayedDeathFrames;
	Bool m_immortalUntilDeath;
	Bool m_doHealthCheck;
	const FXList* m_invulnerableFX;
	const UpgradeTemplate* m_prerequisiteUpgrade;

	DelayedDeathBodyModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: it dies at once */
//-------------------------------------------------------------------------------------------------
class DelayedDeathBody : public RespawnBody
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( DelayedDeathBody, "DelayedDeathBody" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( DelayedDeathBody, DelayedDeathBodyModuleData )

public:

	DelayedDeathBody( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration
};

#endif // _DELAYEDDEATHBODY_H_
