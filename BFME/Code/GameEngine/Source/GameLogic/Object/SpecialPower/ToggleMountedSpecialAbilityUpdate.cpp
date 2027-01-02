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

// FILE: ToggleMountedSpecialAbilityUpdate.cpp ////////////////////////////////////////////////////
// Desc:   Lets a hero mount or dismount
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "ToggleMountedSpecialAbilityUpdate.h"

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
ToggleMountedSpecialAbilityUpdateModuleData::ToggleMountedSpecialAbilityUpdateModuleData()
{
	m_opacityTarget = 0.0f;
	m_triggerInstantlyOnCreate = FALSE;
	m_cancelDisguiseWhenDismounting = FALSE;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void ToggleMountedSpecialAbilityUpdateModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	SpecialAbilityUpdateModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "OpacityTarget", INI::parseReal, NULL, offsetof( ToggleMountedSpecialAbilityUpdateModuleData, m_opacityTarget ) },
		{ "TriggerInstantlyOnCreate", INI::parseBool, NULL, offsetof( ToggleMountedSpecialAbilityUpdateModuleData, m_triggerInstantlyOnCreate ) },
		{ "CancelDisguiseWhenDismounting", INI::parseBool, NULL, offsetof( ToggleMountedSpecialAbilityUpdateModuleData, m_cancelDisguiseWhenDismounting ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
ToggleMountedSpecialAbilityUpdate::ToggleMountedSpecialAbilityUpdate( Thing *thing, const ModuleData* moduleData ) :
	SpecialAbilityUpdate( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
ToggleMountedSpecialAbilityUpdate::~ToggleMountedSpecialAbilityUpdate( void )
{
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void ToggleMountedSpecialAbilityUpdate::crc( Xfer *xfer )
{
	SpecialAbilityUpdate::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void ToggleMountedSpecialAbilityUpdate::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	SpecialAbilityUpdate::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void ToggleMountedSpecialAbilityUpdate::loadPostProcess( void )
{
	SpecialAbilityUpdate::loadPostProcess();
}
