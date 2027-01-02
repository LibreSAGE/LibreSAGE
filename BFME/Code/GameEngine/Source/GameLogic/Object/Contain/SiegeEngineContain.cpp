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

// FILE: SiegeEngineContain.cpp ///////////////////////////////////////////////////////////////////
// Desc:   A siege engine that is moved by a crew
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "SiegeEngineContain.h"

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
SiegeEngineContainModuleData::SiegeEngineContainModuleData()
{
	m_crewMax = 0;
	m_speedPercentPerCrew = 1.0f;
	m_crewAllowedToFire = FALSE;
	m_transferSelection = FALSE;
	m_initialCrew.count = 0;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void SiegeEngineContainModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	TransportContainModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "CrewFilter", INI::parseAsciiStringVector, NULL, offsetof( SiegeEngineContainModuleData, m_crewFilter ) },
		{ "CrewMax", INI::parseInt, NULL, offsetof( SiegeEngineContainModuleData, m_crewMax ) },
		{ "SpeedPercentPerCrew", INI::parsePercentToReal, NULL, offsetof( SiegeEngineContainModuleData, m_speedPercentPerCrew ) },
		{ "CrewAllowedToFire", INI::parseBool, NULL, offsetof( SiegeEngineContainModuleData, m_crewAllowedToFire ) },
		{ "ObjectStatusOfCrew", ObjectStatusMaskType::parseFromINI, NULL, offsetof( SiegeEngineContainModuleData, m_objectStatusOfCrew ) },
		{ "TransferSelection", INI::parseBool, NULL, offsetof( SiegeEngineContainModuleData, m_transferSelection ) },
		{ "InitialCrew", parseInitialCrew, NULL, offsetof( SiegeEngineContainModuleData, m_initialCrew ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
SiegeEngineContain::SiegeEngineContain( Thing *thing, const ModuleData* moduleData ) :
	TransportContain( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
SiegeEngineContain::~SiegeEngineContain( void )
{
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void SiegeEngineContain::crc( Xfer *xfer )
{
	TransportContain::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void SiegeEngineContain::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	TransportContain::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void SiegeEngineContain::loadPostProcess( void )
{
	TransportContain::loadPostProcess();
}
