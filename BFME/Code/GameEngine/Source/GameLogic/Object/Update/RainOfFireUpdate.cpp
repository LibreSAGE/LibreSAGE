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

// FILE: RainOfFireUpdate.cpp /////////////////////////////////////////////////////////////////////
// Desc:   Lets fire fall from a dark sky
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "RainOfFireUpdate.h"

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
RainOfFireUpdateModuleData::RainOfFireUpdateModuleData()
{
	m_startRainTime = 30 * LOGICFRAMES_PER_SECOND;
	m_darknessFadeTime = 24 * LOGICFRAMES_PER_SECOND;
	m_rainEmitterHeight = 100.0f;
	m_darknessLevel = 0.25f;
	m_jitterRadius = 0.0f;
	m_damagePerSecondMin = 1.0f;
	m_damagePerSecondMax = 1.0f;
	m_damagePerSecondRampupTime = 0.0f;
	m_rainOffset.x = 0.0f;
	m_rainOffset.y = 0.0f;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void RainOfFireUpdateModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	UpdateModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "StartRainTime", INI::parseDurationUnsignedInt, NULL, offsetof( RainOfFireUpdateModuleData, m_startRainTime ) },
		{ "DarknessFadeTime", INI::parseDurationUnsignedInt, NULL, offsetof( RainOfFireUpdateModuleData, m_darknessFadeTime ) },
		{ "RainEmitterHeight", INI::parsePositiveNonZeroReal, NULL, offsetof( RainOfFireUpdateModuleData, m_rainEmitterHeight ) },
		{ "DarknessLevel", INI::parsePositiveNonZeroReal, NULL, offsetof( RainOfFireUpdateModuleData, m_darknessLevel ) },
		{ "JitterRadius", INI::parseReal, NULL, offsetof( RainOfFireUpdateModuleData, m_jitterRadius ) },
		{ "DPSMin", INI::parsePositiveNonZeroReal, NULL, offsetof( RainOfFireUpdateModuleData, m_damagePerSecondMin ) },
		{ "DPSMax", INI::parsePositiveNonZeroReal, NULL, offsetof( RainOfFireUpdateModuleData, m_damagePerSecondMax ) },
		{ "DPSRampupTime", INI::parseDurationReal, NULL, offsetof( RainOfFireUpdateModuleData, m_damagePerSecondRampupTime ) },
		{ "RainOffset", INI::parseCoord2D, NULL, offsetof( RainOfFireUpdateModuleData, m_rainOffset ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
RainOfFireUpdate::RainOfFireUpdate( Thing *thing, const ModuleData* moduleData ) :
	UpdateModule( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
RainOfFireUpdate::~RainOfFireUpdate( void )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
UpdateSleepTime RainOfFireUpdate::update()
{
	return UPDATE_SLEEP_FOREVER;
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void RainOfFireUpdate::crc( Xfer *xfer )
{
	UpdateModule::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void RainOfFireUpdate::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	UpdateModule::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void RainOfFireUpdate::loadPostProcess( void )
{
	UpdateModule::loadPostProcess();
}
