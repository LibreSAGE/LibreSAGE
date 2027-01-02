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

// FILE: HordeSiegeEngineContain.cpp //////////////////////////////////////////////////////////////
// Desc:   A siege engine that is moved by a horde
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "HordeSiegeEngineContain.h"

//-------------------------------------------------------------------------------------------------
/** <object> [count]. The name of this function is guessed. */
//-------------------------------------------------------------------------------------------------
static void parseInitialCrew( INI *ini, void *instance, void *store, const void * /*userData*/ )
{
	TransportContainModuleData::InitialPayload *crew = (TransportContainModuleData::InitialPayload *)store;
	crew->name = ini->getNextToken();
	const char *count = ini->getNextTokenOrNull();
	crew->count = count ? INI::scanInt( count ) : 1;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
HordeSiegeEngineContainModuleData::HordeSiegeEngineContainModuleData()
{
	m_crewMax = 0;
	m_speedPercentPerCrew = 1.0f;
	m_crewAllowedToFire = FALSE;
	m_initialCrew.count = 0;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void HordeSiegeEngineContainModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	TransportContainModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "CrewFilter", INI::parseAsciiStringVector, NULL, offsetof( HordeSiegeEngineContainModuleData, m_crewFilter ) },
		{ "CrewMax", INI::parseInt, NULL, offsetof( HordeSiegeEngineContainModuleData, m_crewMax ) },
		{ "SpeedPercentPerCrew", INI::parsePercentToReal, NULL, offsetof( HordeSiegeEngineContainModuleData, m_speedPercentPerCrew ) },
		{ "CrewAllowedToFire", INI::parseBool, NULL, offsetof( HordeSiegeEngineContainModuleData, m_crewAllowedToFire ) },
		{ "ObjectStatusOfCrew", ObjectStatusMaskType::parseFromINI, NULL, offsetof( HordeSiegeEngineContainModuleData, m_objectStatusOfCrew ) },
		{ "InitialCrew", parseInitialCrew, NULL, offsetof( HordeSiegeEngineContainModuleData, m_initialCrew ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
HordeSiegeEngineContain::HordeSiegeEngineContain( Thing *thing, const ModuleData* moduleData ) :
	HordeTransportContain( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
HordeSiegeEngineContain::~HordeSiegeEngineContain( void )
{
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void HordeSiegeEngineContain::crc( Xfer *xfer )
{
	HordeTransportContain::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void HordeSiegeEngineContain::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	HordeTransportContain::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void HordeSiegeEngineContain::loadPostProcess( void )
{
	HordeTransportContain::loadPostProcess();
}
