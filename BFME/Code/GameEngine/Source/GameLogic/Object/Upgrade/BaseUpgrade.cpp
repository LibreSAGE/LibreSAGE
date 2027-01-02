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

// FILE: BaseUpgrade.cpp //////////////////////////////////////////////////////////////////////////
// Desc:   Places a building at one of the spots of a base
//         The name of the module comes from the original, that of this file is guessed.
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "BaseUpgrade.h"

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
BaseUpgradeModuleData::BaseUpgradeModuleData()
{
	m_buildingTemplateName = "NONE";
	m_placementPrefix = "NONE";
	m_placementIndex = 0;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void BaseUpgradeModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	UpgradeModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "BuildingTemplateName", INI::parseAsciiString, NULL, offsetof( BaseUpgradeModuleData, m_buildingTemplateName ) },
		{ "PlacementPrefix", INI::parseAsciiString, NULL, offsetof( BaseUpgradeModuleData, m_placementPrefix ) },
		{ "PlacementIndex", INI::parseInt, NULL, offsetof( BaseUpgradeModuleData, m_placementIndex ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
BaseUpgrade::BaseUpgrade( Thing *thing, const ModuleData* moduleData ) :
	UpgradeModule( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
BaseUpgrade::~BaseUpgrade( void )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void BaseUpgrade::upgradeImplementation( void )
{
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void BaseUpgrade::crc( Xfer *xfer )
{
	UpgradeModule::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void BaseUpgrade::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	UpgradeModule::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void BaseUpgrade::loadPostProcess( void )
{
	UpgradeModule::loadPostProcess();
}
