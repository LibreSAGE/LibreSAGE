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

// FILE: FreeLifeBody.cpp /////////////////////////////////////////////////////////////////////////
// Desc:   A body that gets back a part of its health once instead of dying
//         The name of the module comes from the original, that of this file is guessed.
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "FreeLifeBody.h"

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
FreeLifeBodyModuleData::FreeLifeBodyModuleData()
{
	m_healthPercent = 0.0f;
	m_frames = 0;
	m_invincible = FALSE;
	m_prerequisiteUpgrade = NULL;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void FreeLifeBodyModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	RespawnBodyModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "FreeLifeHealthPercent", INI::parsePercentToReal, NULL, offsetof( FreeLifeBodyModuleData, m_healthPercent ) },
		{ "FreeLifeTime", INI::parseDurationUnsignedInt, NULL, offsetof( FreeLifeBodyModuleData, m_frames ) },
		{ "FreeLifeInvincible", INI::parseBool, NULL, offsetof( FreeLifeBodyModuleData, m_invincible ) },
		{ "FreeLifePrerequisiteUpgrade", INI::parseUpgradeTemplate, NULL, offsetof( FreeLifeBodyModuleData, m_prerequisiteUpgrade ) },
		{ "FreeLifeAnimAndDuration", AnimAndDuration::parse, NULL, offsetof( FreeLifeBodyModuleData, m_animAndDuration ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
FreeLifeBody::FreeLifeBody( Thing *thing, const ModuleData* moduleData ) :
	RespawnBody( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
FreeLifeBody::~FreeLifeBody( void )
{
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void FreeLifeBody::crc( Xfer *xfer )
{
	RespawnBody::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void FreeLifeBody::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	RespawnBody::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void FreeLifeBody::loadPostProcess( void )
{
	RespawnBody::loadPostProcess();
}
