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

// FILE: CastleMemberBehavior.h ///////////////////////////////////////////////////////////////////
// Desc:   An object that belongs to a castle or a camp
//         The name of the module comes from the original, that of this file is guessed.
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _CASTLEMEMBERBEHAVIOR_H_
#define _CASTLEMEMBERBEHAVIOR_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "GameLogic/Module/UpdateModule.h"

// The names of the members are guessed.

//-------------------------------------------------------------------------------------------------
class CastleMemberBehaviorModuleData : public UpdateModuleData
{
public:
	AsciiString m_underAttackEvaEvent;	///< name of an EvaEvent, as the others
	AsciiString m_underAttackAllyEvaEvent;
	AsciiString m_underAttackEvaEventIfKeep;
	AsciiString m_underAttackAllyEvaEventIfKeep;
	AsciiString m_campDestroyedOwnerEvaEvent;
	AsciiString m_campDestroyedAllyEvaEvent;
	AsciiString m_campDestroyedAttackerEvaEvent;
	DynamicAudioEventRTS* m_beingBuiltSound;
	Bool m_storeUpgradePrice;
	Bool m_countsForEvaCastleBreached;

	CastleMemberBehaviorModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: it does nothing */
//-------------------------------------------------------------------------------------------------
class CastleMemberBehavior : public UpdateModule
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( CastleMemberBehavior, "CastleMemberBehavior" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( CastleMemberBehavior, CastleMemberBehaviorModuleData )

public:

	CastleMemberBehavior( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration

	virtual UpdateSleepTime update();
};

#endif // _CASTLEMEMBERBEHAVIOR_H_
