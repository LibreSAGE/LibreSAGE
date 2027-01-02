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

// FILE: GateOpenAndCloseBehavior.h ///////////////////////////////////////////////////////////////
// Desc:   Opens and closes a gate
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _GATEOPENANDCLOSEBEHAVIOR_H_
#define _GATEOPENANDCLOSEBEHAVIOR_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include <vector>
#include "GameLogic/Module/UpdateModule.h"

// The names of the members are guessed.

//-------------------------------------------------------------------------------------------------
class GateOpenAndCloseBehaviorModuleData : public UpdateModuleData
{
public:
	Bool m_openByDefault;
	UnsignedInt m_resetTime;	///< until it goes back to the default
	UnsignedInt m_percentOpenForPathing;	///< units get through from here on
	AsciiString m_proxy;	///< name of the object with the GateProxyBehavior
	std::vector<AsciiString> m_geometryForOpen;	///< names of the shapes
	std::vector<AsciiString> m_geometryForClosed;	///< names of the shapes
	DynamicAudioEventRTS* m_soundOpeningGateLoop;
	DynamicAudioEventRTS* m_soundFinishedOpeningGate;
	DynamicAudioEventRTS* m_soundClosingGateLoop;
	DynamicAudioEventRTS* m_soundFinishedClosingGate;
	UnsignedInt m_timeBeforePlayingOpenSound;
	UnsignedInt m_timeBeforePlayingClosedSound;

	GateOpenAndCloseBehaviorModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: the gate stays as it is. In the original it is a collide module, too */
//-------------------------------------------------------------------------------------------------
class GateOpenAndCloseBehavior : public UpdateModule
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( GateOpenAndCloseBehavior, "GateOpenAndCloseBehavior" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( GateOpenAndCloseBehavior, GateOpenAndCloseBehaviorModuleData )

public:

	GateOpenAndCloseBehavior( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration

	virtual UpdateSleepTime update();
};

#endif // _GATEOPENANDCLOSEBEHAVIOR_H_
