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

// FILE: DevastatelSpecialPower.cpp ///////////////////////////////////////////////////////////////
// Desc:   Destroys trees and turns them into resources
//         The name of the file is spelled like this in the original, too.
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "DevastatelSpecialPower.h"

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
DevastateSpecialPowerModuleData::DevastateSpecialPowerModuleData()
{
	m_radius = 0.0f;
	m_fx = NULL;
	m_treeValueMultiplier = 0.0f;
	m_treeValueTotalCap = 0.0f;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void DevastateSpecialPowerModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	SpecialPowerModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "Radius", INI::parseReal, NULL, offsetof( DevastateSpecialPowerModuleData, m_radius ) },
		{ "FX", INI::parseFXList, NULL, offsetof( DevastateSpecialPowerModuleData, m_fx ) },
		{ "TreeValueMultiplier", INI::parsePercentToReal, NULL, offsetof( DevastateSpecialPowerModuleData, m_treeValueMultiplier ) },
		{ "TreeValueTotalCap", INI::parseReal, NULL, offsetof( DevastateSpecialPowerModuleData, m_treeValueTotalCap ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
DevastateSpecialPower::DevastateSpecialPower( Thing *thing, const ModuleData* moduleData ) :
	SpecialPowerModule( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
DevastateSpecialPower::~DevastateSpecialPower( void )
{
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void DevastateSpecialPower::crc( Xfer *xfer )
{
	SpecialPowerModule::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void DevastateSpecialPower::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	SpecialPowerModule::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void DevastateSpecialPower::loadPostProcess( void )
{
	SpecialPowerModule::loadPostProcess();
}
