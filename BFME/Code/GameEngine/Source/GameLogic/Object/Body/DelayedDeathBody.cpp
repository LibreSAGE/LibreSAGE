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

// FILE: DelayedDeathBody.cpp /////////////////////////////////////////////////////////////////////
// Desc:   A body that dies some time after its health is gone, such as that of a Mumakil
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "DelayedDeathBody.h"

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
DelayedDeathBodyModuleData::DelayedDeathBodyModuleData()
{
	m_delayedDeathFrames = 0;
	m_immortalUntilDeath = TRUE;
	m_doHealthCheck = TRUE;
	m_invulnerableFX = NULL;
	m_prerequisiteUpgrade = NULL;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void DelayedDeathBodyModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	RespawnBodyModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "DelayedDeathTime", INI::parseDurationUnsignedInt, NULL, offsetof( DelayedDeathBodyModuleData, m_delayedDeathFrames ) },
		{ "ImmortalUntilDeathTime", INI::parseBool, NULL, offsetof( DelayedDeathBodyModuleData, m_immortalUntilDeath ) },
		{ "DoHealthCheck", INI::parseBool, NULL, offsetof( DelayedDeathBodyModuleData, m_doHealthCheck ) },
		{ "InvulnerableFX", INI::parseFXList, NULL, offsetof( DelayedDeathBodyModuleData, m_invulnerableFX ) },
		{ "DelayedDeathPrerequisiteUpgrade", INI::parseUpgradeTemplate, NULL, offsetof( DelayedDeathBodyModuleData, m_prerequisiteUpgrade ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
DelayedDeathBody::DelayedDeathBody( Thing *thing, const ModuleData* moduleData ) :
	RespawnBody( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
DelayedDeathBody::~DelayedDeathBody( void )
{
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void DelayedDeathBody::crc( Xfer *xfer )
{
	RespawnBody::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void DelayedDeathBody::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	RespawnBody::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void DelayedDeathBody::loadPostProcess( void )
{
	RespawnBody::loadPostProcess();
}
