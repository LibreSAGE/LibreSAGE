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

// FILE: CivilianSpawnCollide.cpp /////////////////////////////////////////////////////////////////
// Desc:   Deletes the civilians that run into the object, such as the door of a house
//         The name of the module comes from the original, that of this file is guessed.
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "CivilianSpawnCollide.h"

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
CivilianSpawnCollideModuleData::CivilianSpawnCollideModuleData()
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void CivilianSpawnCollideModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	CollideModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "DeleteObjectFilter", INI::parseAsciiStringVector, NULL, offsetof( CivilianSpawnCollideModuleData, m_deleteObjectFilter ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
CivilianSpawnCollide::CivilianSpawnCollide( Thing *thing, const ModuleData* moduleData ) :
	CollideModule( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
CivilianSpawnCollide::~CivilianSpawnCollide( void )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void CivilianSpawnCollide::onCollide( Object * /*other*/, const Coord3D * /*loc*/, const Coord3D * /*normal*/ )
{
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void CivilianSpawnCollide::crc( Xfer *xfer )
{
	CollideModule::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void CivilianSpawnCollide::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	CollideModule::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void CivilianSpawnCollide::loadPostProcess( void )
{
	CollideModule::loadPostProcess();
}
