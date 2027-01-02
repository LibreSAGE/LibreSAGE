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

// FILE: RespawnBody.cpp //////////////////////////////////////////////////////////////////////////
// Desc:   The body of a hero, who can come back after dying
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "RespawnBody.h"

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
RespawnBodyModuleData::RespawnBodyModuleData()
{
	m_canRespawn = TRUE;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void RespawnBodyModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	ActiveBodyModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "PermanentlyKilledByFilter", INI::parseAsciiStringVector, NULL, offsetof( RespawnBodyModuleData, m_permanentlyKilledByFilter ) },
		{ "CanRespawn", INI::parseBool, NULL, offsetof( RespawnBodyModuleData, m_canRespawn ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
RespawnBody::RespawnBody( Thing *thing, const ModuleData* moduleData ) :
	ActiveBody( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
RespawnBody::~RespawnBody( void )
{
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void RespawnBody::crc( Xfer *xfer )
{
	ActiveBody::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void RespawnBody::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	ActiveBody::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void RespawnBody::loadPostProcess( void )
{
	ActiveBody::loadPostProcess();
}
