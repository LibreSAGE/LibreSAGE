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

// FILE: AODHordeContain.h ////////////////////////////////////////////////////////////////////////
// Desc:   The horde of the army of the dead, that waves like a sea
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _AODHORDECONTAIN_H_
#define _AODHORDECONTAIN_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "GameLogic/Object/Contain/HordeContain/HordeContain.h"

// The names of the members are guessed.

//-------------------------------------------------------------------------------------------------
class AODHordeContainModuleData : public HordeContainModuleData
{
public:
	Real m_frequencyScale;
	Real m_frequencyRandomness;
	Real m_amplitudeScale;
	Real m_amplitudeRandomness;
	Real m_stillAmplitude;
	Real m_frequencyScaleZ;
	Real m_frequencyRandomnessZ;
	Real m_amplitudeScaleZ;
	Real m_amplitudeRandomnessZ;
	Real m_stillAmplitudeZ;
	Real m_oathFulfilledZFactor;
	Real m_largeUnitHeightFactor;
	Real m_largeUnitMinHeight;
	Real m_largeUnitMaxHeight;
	UnsignedInt m_largeUnitTimeout;
	Real m_largeUnitTailOff;
	Real m_scatterSpeedFactor;
	Real m_scatterRandomness;

	AODHordeContainModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: it behaves like a HordeContain. The units do not wave */
//-------------------------------------------------------------------------------------------------
class AODHordeContain : public HordeContain
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( AODHordeContain, "AODHordeContain" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( AODHordeContain, AODHordeContainModuleData )

public:

	AODHordeContain( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration
};

#endif // _AODHORDECONTAIN_H_
