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

// FILE: EmotionTrackerUpdate.h ///////////////////////////////////////////////////////////////////
// Desc:   Gives an object emotions, such as fear of a monster or cheers for a hero
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _EMOTIONTRACKERUPDATE_H_
#define _EMOTIONTRACKERUPDATE_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include <vector>
#include "GameLogic/System/EmotionNugget.h"
#include "GameLogic/Module/UpdateModule.h"

// The names of the members are guessed.

//-------------------------------------------------------------------------------------------------
class EmotionTrackerUpdateModuleData : public UpdateModuleData
{
public:
	Real m_tauntAndPointDistance;
	UnsignedInt m_tauntAndPointUpdateDelay;
	std::vector<AsciiString> m_tauntAndPointExcluded;	///< the types of object it names, see ObjectFilter.cpp
	std::vector<AsciiString> m_afraidOf;	///< the types of object it names, see ObjectFilter.cpp
	std::vector<AsciiString> m_alwaysAfraidOf;	///< the types of object it names, see ObjectFilter.cpp
	std::vector<AsciiString> m_pointAt;	///< the types of object it names, see ObjectFilter.cpp
	Real m_heroScanDistance;
	Real m_fearScanDistance;
	Real m_quarrelProbability;
	Bool m_ignoreVeterancy;
	std::vector<EmotionNugget> m_emotions;

	EmotionTrackerUpdateModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: there are no emotions */
//-------------------------------------------------------------------------------------------------
class EmotionTrackerUpdate : public UpdateModule
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( EmotionTrackerUpdate, "EmotionTrackerUpdate" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( EmotionTrackerUpdate, EmotionTrackerUpdateModuleData )

public:

	EmotionTrackerUpdate( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration

	virtual UpdateSleepTime update();
};

#endif // _EMOTIONTRACKERUPDATE_H_
