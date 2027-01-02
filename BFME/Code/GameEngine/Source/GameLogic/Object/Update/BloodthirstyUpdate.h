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

// FILE: BloodthirstyUpdate.h /////////////////////////////////////////////////////////////////////
// Desc:   Lets a unit kill some of its own side to get stronger
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _BLOODTHIRSTYUPDATE_H_
#define _BLOODTHIRSTYUPDATE_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include <vector>
#include "Common/AudioEventRTS.h"
#include "GameLogic/Module/UpdateModule.h"

// The names of the members are guessed.

//-------------------------------------------------------------------------------------------------
class BloodthirstyUpdateModuleData : public UpdateModuleData
{
public:
	std::vector<AsciiString> m_sacrificeFilter;	///< the types of object it names, see ObjectFilter.cpp
	UnsignedInt m_numToSacrifice;
	AudioEventRTS m_initiateVoice;
	AudioEventRTS m_initiateVoice2;

	BloodthirstyUpdateModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: nobody is killed */
//-------------------------------------------------------------------------------------------------
class BloodthirstyUpdate : public UpdateModule
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( BloodthirstyUpdate, "BloodthirstyUpdate" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( BloodthirstyUpdate, BloodthirstyUpdateModuleData )

public:

	BloodthirstyUpdate( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration

	virtual UpdateSleepTime update();
};

#endif // _BLOODTHIRSTYUPDATE_H_
