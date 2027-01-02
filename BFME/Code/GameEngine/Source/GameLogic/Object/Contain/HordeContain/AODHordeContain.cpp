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

// FILE: AODHordeContain.cpp //////////////////////////////////////////////////////////////////////
// Desc:   The horde of the army of the dead, that waves like a sea
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "AODHordeContain.h"

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
AODHordeContainModuleData::AODHordeContainModuleData()
{
	m_frequencyScale = 0.0f;
	m_frequencyRandomness = 0.0f;
	m_amplitudeScale = 0.0f;
	m_amplitudeRandomness = 0.0f;
	m_stillAmplitude = 0.0f;
	m_frequencyScaleZ = 0.0f;
	m_frequencyRandomnessZ = 0.0f;
	m_amplitudeScaleZ = 0.0f;
	m_amplitudeRandomnessZ = 0.0f;
	m_stillAmplitudeZ = 0.0f;
	m_oathFulfilledZFactor = 1.0f;
	m_largeUnitHeightFactor = 0.45f;
	m_largeUnitMinHeight = 0.0f;
	m_largeUnitMaxHeight = 999999.0f;
	m_largeUnitTimeout = 2 * LOGICFRAMES_PER_SECOND / 5;
	m_largeUnitTailOff = 1.0f;
	m_scatterSpeedFactor = 0.3f;
	m_scatterRandomness = 0.4f;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void AODHordeContainModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	HordeContainModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "FrequencyScale", INI::parseReal, NULL, offsetof( AODHordeContainModuleData, m_frequencyScale ) },
		{ "FrequencyRandomness", INI::parseReal, NULL, offsetof( AODHordeContainModuleData, m_frequencyRandomness ) },
		{ "AmplitudeScale", INI::parseReal, NULL, offsetof( AODHordeContainModuleData, m_amplitudeScale ) },
		{ "AmplitudeRandomness", INI::parseReal, NULL, offsetof( AODHordeContainModuleData, m_amplitudeRandomness ) },
		{ "StillAmplitude", INI::parseReal, NULL, offsetof( AODHordeContainModuleData, m_stillAmplitude ) },
		{ "FrequencyScaleZ", INI::parseReal, NULL, offsetof( AODHordeContainModuleData, m_frequencyScaleZ ) },
		{ "FrequencyRandomnessZ", INI::parseReal, NULL, offsetof( AODHordeContainModuleData, m_frequencyRandomnessZ ) },
		{ "AmplitudeScaleZ", INI::parseReal, NULL, offsetof( AODHordeContainModuleData, m_amplitudeScaleZ ) },
		{ "AmplitudeRandomnessZ", INI::parseReal, NULL, offsetof( AODHordeContainModuleData, m_amplitudeRandomnessZ ) },
		{ "StillAmplitudeZ", INI::parseReal, NULL, offsetof( AODHordeContainModuleData, m_stillAmplitudeZ ) },
		{ "OathFulfilledZFactor", INI::parseReal, NULL, offsetof( AODHordeContainModuleData, m_oathFulfilledZFactor ) },
		{ "LargeUnitHeightFactor", INI::parseReal, NULL, offsetof( AODHordeContainModuleData, m_largeUnitHeightFactor ) },
		{ "LargeUnitMinHeight", INI::parseReal, NULL, offsetof( AODHordeContainModuleData, m_largeUnitMinHeight ) },
		{ "LargeUnitMaxHeight", INI::parseReal, NULL, offsetof( AODHordeContainModuleData, m_largeUnitMaxHeight ) },
		{ "LargeUnitTimeout", INI::parseDurationUnsignedInt, NULL, offsetof( AODHordeContainModuleData, m_largeUnitTimeout ) },
		{ "LargeUnitTailOff", INI::parseReal, NULL, offsetof( AODHordeContainModuleData, m_largeUnitTailOff ) },
		{ "ScatterSpeedFactor", INI::parseReal, NULL, offsetof( AODHordeContainModuleData, m_scatterSpeedFactor ) },
		{ "ScatterRandomness", INI::parseReal, NULL, offsetof( AODHordeContainModuleData, m_scatterRandomness ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
AODHordeContain::AODHordeContain( Thing *thing, const ModuleData* moduleData ) :
	HordeContain( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
AODHordeContain::~AODHordeContain( void )
{
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void AODHordeContain::crc( Xfer *xfer )
{
	HordeContain::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void AODHordeContain::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	HordeContain::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void AODHordeContain::loadPostProcess( void )
{
	HordeContain::loadPostProcess();
}
