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

// FILE: CivilianSpawnUpdate.cpp //////////////////////////////////////////////////////////////////
// Desc:   Creates civilians that run away, such as at the doors of a house
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "CivilianSpawnUpdate.h"

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
CivilianSpawnUpdateModuleData::CivilianSpawnUpdateModuleData()
{
	m_spawnDelayTime = LOGICFRAMES_PER_SECOND;
	m_maximumDistance = 300;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void CivilianSpawnUpdateModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	UpdateModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "SpawnDelayTime", INI::parseDurationUnsignedInt, NULL, offsetof( CivilianSpawnUpdateModuleData, m_spawnDelayTime ) },
		{ "MaximumDistance", INI::parseInt, NULL, offsetof( CivilianSpawnUpdateModuleData, m_maximumDistance ) },
		{ "RunToFilter", INI::parseAsciiStringVector, NULL, offsetof( CivilianSpawnUpdateModuleData, m_runToFilter ) },
		{ "Civilian", INI::parseAsciiStringVector, NULL, offsetof( CivilianSpawnUpdateModuleData, m_civilians ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
CivilianSpawnUpdate::CivilianSpawnUpdate( Thing *thing, const ModuleData* moduleData ) :
	UpdateModule( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
CivilianSpawnUpdate::~CivilianSpawnUpdate( void )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
UpdateSleepTime CivilianSpawnUpdate::update()
{
	return UPDATE_SLEEP_FOREVER;
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void CivilianSpawnUpdate::crc( Xfer *xfer )
{
	UpdateModule::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void CivilianSpawnUpdate::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	UpdateModule::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void CivilianSpawnUpdate::loadPostProcess( void )
{
	UpdateModule::loadPostProcess();
}
