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

// FILE: HordeGarrisonContain.cpp /////////////////////////////////////////////////////////////////
// Desc:   A building that hordes can garrison
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "HordeGarrisonContain.h"

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
HordeGarrisonContainModuleData::HordeGarrisonContainModuleData()
{
	m_maxHordeCapacity = 0;
	m_exitDelay = 0;
	m_entryOffset.zero();
	m_entryPosition.zero();
	m_exitOffset.zero();
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void HordeGarrisonContainModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	GarrisonContainModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "MaxHordeCapacity", INI::parseInt, NULL, offsetof( HordeGarrisonContainModuleData, m_maxHordeCapacity ) },
		{ "ExitDelay", INI::parseDurationUnsignedInt, NULL, offsetof( HordeGarrisonContainModuleData, m_exitDelay ) },
		{ "EntryOffset", INI::parseCoord3D, NULL, offsetof( HordeGarrisonContainModuleData, m_entryOffset ) },
		{ "EntryPosition", INI::parseCoord3D, NULL, offsetof( HordeGarrisonContainModuleData, m_entryPosition ) },
		{ "ExitOffset", INI::parseCoord3D, NULL, offsetof( HordeGarrisonContainModuleData, m_exitOffset ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
HordeGarrisonContain::HordeGarrisonContain( Thing *thing, const ModuleData* moduleData ) :
	GarrisonContain( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
HordeGarrisonContain::~HordeGarrisonContain( void )
{
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void HordeGarrisonContain::crc( Xfer *xfer )
{
	GarrisonContain::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void HordeGarrisonContain::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	GarrisonContain::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void HordeGarrisonContain::loadPostProcess( void )
{
	GarrisonContain::loadPostProcess();
}
