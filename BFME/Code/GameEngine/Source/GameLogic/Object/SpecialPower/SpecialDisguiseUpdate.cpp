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

// FILE: SpecialDisguiseUpdate.cpp ////////////////////////////////////////////////////////////////
// Desc:   Disguises a hero as another object
//         The name of the module comes from the original, that of this file is guessed.
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "SpecialDisguiseUpdate.h"

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
SpecialDisguiseUpdateModuleData::SpecialDisguiseUpdateModuleData()
{
	m_opacityTarget = 0.0f;
	m_triggerInstantlyOnCreate = FALSE;
	m_disguiseFX = NULL;
	m_forceMountedWhenDisguising = FALSE;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void SpecialDisguiseUpdateModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	SpecialAbilityUpdateModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "OpacityTarget", INI::parseReal, NULL, offsetof( SpecialDisguiseUpdateModuleData, m_opacityTarget ) },
		{ "TriggerInstantlyOnCreate", INI::parseBool, NULL, offsetof( SpecialDisguiseUpdateModuleData, m_triggerInstantlyOnCreate ) },
		{ "DisguiseAsTemplate", INI::parseAsciiString, NULL, offsetof( SpecialDisguiseUpdateModuleData, m_disguiseAsTemplate ) },
		{ "DisguisedAsTemplate_EnemyPerspective", INI::parseAsciiString, NULL, offsetof( SpecialDisguiseUpdateModuleData, m_disguisedAsTemplateEnemyPerspective ) },
		{ "DisguiseFX", INI::parseFXList, NULL, offsetof( SpecialDisguiseUpdateModuleData, m_disguiseFX ) },
		{ "ForceMountedWhenDisguising", INI::parseBool, NULL, offsetof( SpecialDisguiseUpdateModuleData, m_forceMountedWhenDisguising ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
SpecialDisguiseUpdate::SpecialDisguiseUpdate( Thing *thing, const ModuleData* moduleData ) :
	SpecialAbilityUpdate( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
SpecialDisguiseUpdate::~SpecialDisguiseUpdate( void )
{
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void SpecialDisguiseUpdate::crc( Xfer *xfer )
{
	SpecialAbilityUpdate::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void SpecialDisguiseUpdate::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	SpecialAbilityUpdate::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void SpecialDisguiseUpdate::loadPostProcess( void )
{
	SpecialAbilityUpdate::loadPostProcess();
}
