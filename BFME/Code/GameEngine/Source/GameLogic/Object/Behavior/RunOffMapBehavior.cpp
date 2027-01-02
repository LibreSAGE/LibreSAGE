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

// FILE: RunOffMapBehavior.cpp ////////////////////////////////////////////////////////////////////
// Desc:   Lets a unit leave the map
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "RunOffMapBehavior.h"

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
RunOffMapBehaviorModuleData::RunOffMapBehaviorModuleData()
{
	m_requiresSpecificTrigger = FALSE;
	m_dieOnMap = FALSE;
	m_runToLocation.x = 10.0f;
	m_runToLocation.y = 10.0f;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void RunOffMapBehaviorModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	BehaviorModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "RequiresSpecificTrigger", INI::parseBool, NULL, offsetof( RunOffMapBehaviorModuleData, m_requiresSpecificTrigger ) },
		{ "RunOffMapWaypointName", INI::parseAsciiString, NULL, offsetof( RunOffMapBehaviorModuleData, m_runOffMapWaypointName ) },
		{ "DieOnMap", INI::parseBool, NULL, offsetof( RunOffMapBehaviorModuleData, m_dieOnMap ) },
		{ "RunToLocation", INI::parseCoord2D, NULL, offsetof( RunOffMapBehaviorModuleData, m_runToLocation ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
RunOffMapBehavior::RunOffMapBehavior( Thing *thing, const ModuleData* moduleData ) :
	BehaviorModule( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
RunOffMapBehavior::~RunOffMapBehavior( void )
{
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void RunOffMapBehavior::crc( Xfer *xfer )
{
	BehaviorModule::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void RunOffMapBehavior::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	BehaviorModule::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void RunOffMapBehavior::loadPostProcess( void )
{
	BehaviorModule::loadPostProcess();
}
