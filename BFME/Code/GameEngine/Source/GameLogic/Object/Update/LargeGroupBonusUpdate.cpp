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

// FILE: LargeGroupBonusUpdate.cpp ////////////////////////////////////////////////////////////////
// Desc:   Gives a modifier to a large group of the same units
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "LargeGroupBonusUpdate.h"

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
LargeGroupBonusUpdateModuleData::LargeGroupBonusUpdateModuleData()
{
	m_updateRate = LOGICFRAMES_PER_SECOND;
	m_count = 0;
	m_radius = 0.0f;
	m_rubOffRadius = 20.0f;
	m_alliesOnly = TRUE;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void LargeGroupBonusUpdateModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	UpdateModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "UpdateRate", INI::parseDurationUnsignedInt, NULL, offsetof( LargeGroupBonusUpdateModuleData, m_updateRate ) },
		{ "HordeMemberFilter", INI::parseAsciiStringVector, NULL, offsetof( LargeGroupBonusUpdateModuleData, m_hordeMemberFilter ) },
		{ "Count", INI::parseInt, NULL, offsetof( LargeGroupBonusUpdateModuleData, m_count ) },
		{ "Radius", INI::parseReal, NULL, offsetof( LargeGroupBonusUpdateModuleData, m_radius ) },
		{ "RubOffRadius", INI::parseReal, NULL, offsetof( LargeGroupBonusUpdateModuleData, m_rubOffRadius ) },
		{ "AlliesOnly", INI::parseBool, NULL, offsetof( LargeGroupBonusUpdateModuleData, m_alliesOnly ) },
		{ "FlagSubObjectNames", INI::parseAsciiStringVector, NULL, offsetof( LargeGroupBonusUpdateModuleData, m_flagSubObjectNames ) },
		{ "AttributeModifier", INI::parseAsciiString, NULL, offsetof( LargeGroupBonusUpdateModuleData, m_attributeModifier ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
LargeGroupBonusUpdate::LargeGroupBonusUpdate( Thing *thing, const ModuleData* moduleData ) :
	UpdateModule( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
LargeGroupBonusUpdate::~LargeGroupBonusUpdate( void )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
UpdateSleepTime LargeGroupBonusUpdate::update()
{
	return UPDATE_SLEEP_FOREVER;
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void LargeGroupBonusUpdate::crc( Xfer *xfer )
{
	UpdateModule::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void LargeGroupBonusUpdate::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	UpdateModule::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void LargeGroupBonusUpdate::loadPostProcess( void )
{
	UpdateModule::loadPostProcess();
}
