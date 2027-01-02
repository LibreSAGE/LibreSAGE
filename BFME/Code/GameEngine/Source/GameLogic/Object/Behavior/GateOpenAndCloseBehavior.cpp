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

// FILE: GateOpenAndCloseBehavior.cpp /////////////////////////////////////////////////////////////
// Desc:   Opens and closes a gate
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "GateOpenAndCloseBehavior.h"

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
GateOpenAndCloseBehaviorModuleData::GateOpenAndCloseBehaviorModuleData()
{
	m_openByDefault = FALSE;
	m_resetTime = 10 * LOGICFRAMES_PER_SECOND;
	m_percentOpenForPathing = 50;
	m_soundOpeningGateLoop = NULL;
	m_soundFinishedOpeningGate = NULL;
	m_soundClosingGateLoop = NULL;
	m_soundFinishedClosingGate = NULL;
	m_timeBeforePlayingOpenSound = 0;
	m_timeBeforePlayingClosedSound = 0;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void GateOpenAndCloseBehaviorModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	UpdateModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "OpenByDefault", INI::parseBool, NULL, offsetof( GateOpenAndCloseBehaviorModuleData, m_openByDefault ) },
		{ "ResetTimeInMilliseconds", INI::parseDurationUnsignedInt, NULL, offsetof( GateOpenAndCloseBehaviorModuleData, m_resetTime ) },
		{ "PercentOpenForPathing", INI::parseUnsignedInt, NULL, offsetof( GateOpenAndCloseBehaviorModuleData, m_percentOpenForPathing ) },
		{ "Proxy", INI::parseAsciiString, NULL, offsetof( GateOpenAndCloseBehaviorModuleData, m_proxy ) },
		{ "GeometryForOpen", INI::parseAsciiStringVectorAppend, NULL, offsetof( GateOpenAndCloseBehaviorModuleData, m_geometryForOpen ) },
		{ "GeometryForClosed", INI::parseAsciiStringVectorAppend, NULL, offsetof( GateOpenAndCloseBehaviorModuleData, m_geometryForClosed ) },
		{ "SoundOpeningGateLoop", INI::parseDynamicAudioEventRTS, NULL, offsetof( GateOpenAndCloseBehaviorModuleData, m_soundOpeningGateLoop ) },
		{ "SoundFinishedOpeningGate", INI::parseDynamicAudioEventRTS, NULL, offsetof( GateOpenAndCloseBehaviorModuleData, m_soundFinishedOpeningGate ) },
		{ "SoundClosingGateLoop", INI::parseDynamicAudioEventRTS, NULL, offsetof( GateOpenAndCloseBehaviorModuleData, m_soundClosingGateLoop ) },
		{ "SoundFinishedClosingGate", INI::parseDynamicAudioEventRTS, NULL, offsetof( GateOpenAndCloseBehaviorModuleData, m_soundFinishedClosingGate ) },
		{ "TimeBeforePlayingOpenSound", INI::parseDurationUnsignedInt, NULL, offsetof( GateOpenAndCloseBehaviorModuleData, m_timeBeforePlayingOpenSound ) },
		{ "TimeBeforePlayingClosedSound", INI::parseDurationUnsignedInt, NULL, offsetof( GateOpenAndCloseBehaviorModuleData, m_timeBeforePlayingClosedSound ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
GateOpenAndCloseBehavior::GateOpenAndCloseBehavior( Thing *thing, const ModuleData* moduleData ) :
	UpdateModule( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
GateOpenAndCloseBehavior::~GateOpenAndCloseBehavior( void )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
UpdateSleepTime GateOpenAndCloseBehavior::update()
{
	return UPDATE_SLEEP_FOREVER;
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void GateOpenAndCloseBehavior::crc( Xfer *xfer )
{
	UpdateModule::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void GateOpenAndCloseBehavior::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	UpdateModule::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void GateOpenAndCloseBehavior::loadPostProcess( void )
{
	UpdateModule::loadPostProcess();
}
