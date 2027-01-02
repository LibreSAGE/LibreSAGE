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

// FILE: OneRingPenaltyUpdate.cpp /////////////////////////////////////////////////////////////////
// Desc:   Calls a Nazgul when somebody wears the One Ring for too long
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "OneRingPenaltyUpdate.h"

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
OneRingPenaltyUpdateModuleData::OneRingPenaltyUpdateModuleData()
{
	m_ringTimeBeforeSpawning = 0;
	m_timeSpentRoamingAround = 0;
	m_timeRingPowerSuppressed = 0;
	m_startingDistanceFromMe = 0.0f;
	m_timeFrozenFromPenalty = 0;
	m_discoveredSound = NULL;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void OneRingPenaltyUpdateModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	UpdateModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "SpecialObjectName", INI::parseAsciiString, NULL, offsetof( OneRingPenaltyUpdateModuleData, m_specialObjectName ) },
		{ "RingTimeBeforeSpawning", INI::parseDurationUnsignedInt, NULL, offsetof( OneRingPenaltyUpdateModuleData, m_ringTimeBeforeSpawning ) },
		{ "TimeSpentRoamingAround", INI::parseDurationUnsignedInt, NULL, offsetof( OneRingPenaltyUpdateModuleData, m_timeSpentRoamingAround ) },
		{ "TimeRingPowerSuppressed", INI::parseDurationUnsignedInt, NULL, offsetof( OneRingPenaltyUpdateModuleData, m_timeRingPowerSuppressed ) },
		{ "StartingDistanceFromMe", INI::parseReal, NULL, offsetof( OneRingPenaltyUpdateModuleData, m_startingDistanceFromMe ) },
		{ "TimeFrozenFromPenalty", INI::parseDurationUnsignedInt, NULL, offsetof( OneRingPenaltyUpdateModuleData, m_timeFrozenFromPenalty ) },
		{ "DiscoveredSound", INI::parseDynamicAudioEventRTS, NULL, offsetof( OneRingPenaltyUpdateModuleData, m_discoveredSound ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
OneRingPenaltyUpdate::OneRingPenaltyUpdate( Thing *thing, const ModuleData* moduleData ) :
	UpdateModule( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
OneRingPenaltyUpdate::~OneRingPenaltyUpdate( void )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
UpdateSleepTime OneRingPenaltyUpdate::update()
{
	return UPDATE_SLEEP_FOREVER;
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void OneRingPenaltyUpdate::crc( Xfer *xfer )
{
	UpdateModule::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void OneRingPenaltyUpdate::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	UpdateModule::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void OneRingPenaltyUpdate::loadPostProcess( void )
{
	UpdateModule::loadPostProcess();
}
