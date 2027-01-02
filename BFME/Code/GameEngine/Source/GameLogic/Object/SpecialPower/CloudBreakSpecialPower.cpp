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

// FILE: CloudBreakSpecialPower.cpp ///////////////////////////////////////////////////////////////
// Desc:   Breaks up the clouds and lets sunbeams shine on the map
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "CloudBreakSpecialPower.h"

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
CloudBreakSpecialPowerModuleData::CloudBreakSpecialPowerModuleData()
{
	m_cloudBreakRadius = 10.0f;
	m_cloudBreakFX = NULL;
	m_objectSpacing = 100.0f;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void CloudBreakSpecialPowerModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	SpecialPowerModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "CloudBreakRadius", INI::parseReal, NULL, offsetof( CloudBreakSpecialPowerModuleData, m_cloudBreakRadius ) },
		{ "CloudBreakFX", INI::parseFXList, NULL, offsetof( CloudBreakSpecialPowerModuleData, m_cloudBreakFX ) },
		{ "SunbeamObject", INI::parseAsciiString, NULL, offsetof( CloudBreakSpecialPowerModuleData, m_sunbeamObject ) },
		{ "ObjectSpacing", INI::parseReal, NULL, offsetof( CloudBreakSpecialPowerModuleData, m_objectSpacing ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
CloudBreakSpecialPower::CloudBreakSpecialPower( Thing *thing, const ModuleData* moduleData ) :
	SpecialPowerModule( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
CloudBreakSpecialPower::~CloudBreakSpecialPower( void )
{
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void CloudBreakSpecialPower::crc( Xfer *xfer )
{
	SpecialPowerModule::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void CloudBreakSpecialPower::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	SpecialPowerModule::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void CloudBreakSpecialPower::loadPostProcess( void )
{
	SpecialPowerModule::loadPostProcess();
}
