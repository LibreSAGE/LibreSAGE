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

// FILE: ClearanceTestingSlowDeathBehavior.cpp ////////////////////////////////////////////////////
// Desc:   A slow death that needs free space, such as for a tower that falls over
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "ClearanceTestingSlowDeathBehavior.h"

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
ClearanceTestingSlowDeathBehaviorModuleData::ClearanceTestingSlowDeathBehaviorModuleData() :
	m_clearanceGeometry( GEOMETRY_SPHERE, FALSE, 1.0f, 1.0f, 1.0f )
{
	m_clearanceGeometryOffset.zero();
	m_clearanceMaxHeight = 20.0f;
	m_clearanceMaxHeightFraction = 1.1f;
	m_clearanceMinHeight = -20.0f;
	m_clearanceMinHeightFraction = 1.1f;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void ClearanceTestingSlowDeathBehaviorModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	SlowDeathBehaviorModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "ClearanceGeometryOffset", INI::parseCoord3D, NULL, offsetof( ClearanceTestingSlowDeathBehaviorModuleData, m_clearanceGeometryOffset ) },
		{ "ClearanceMaxHeight", INI::parseReal, NULL, offsetof( ClearanceTestingSlowDeathBehaviorModuleData, m_clearanceMaxHeight ) },
		{ "ClearanceMaxHeightFraction", INI::parseReal, NULL, offsetof( ClearanceTestingSlowDeathBehaviorModuleData, m_clearanceMaxHeightFraction ) },
		{ "ClearanceMinHeight", INI::parseReal, NULL, offsetof( ClearanceTestingSlowDeathBehaviorModuleData, m_clearanceMinHeight ) },
		{ "ClearanceMinHeightFraction", INI::parseReal, NULL, offsetof( ClearanceTestingSlowDeathBehaviorModuleData, m_clearanceMinHeightFraction ) },
		{ "ClearanceGeometry", GeometryInfo::parseGeometryType, NULL, offsetof( ClearanceTestingSlowDeathBehaviorModuleData, m_clearanceGeometry ) },
		{ "ClearanceGeometryMajorRadius", GeometryInfo::parseGeometryMajorRadius, NULL, offsetof( ClearanceTestingSlowDeathBehaviorModuleData, m_clearanceGeometry ) },
		{ "ClearanceGeometryMinorRadius", GeometryInfo::parseGeometryMinorRadius, NULL, offsetof( ClearanceTestingSlowDeathBehaviorModuleData, m_clearanceGeometry ) },
		{ "ClearanceGeometryRotationAnchorOffset", GeometryInfo::parseGeometryRotationAnchorOffset, NULL, offsetof( ClearanceTestingSlowDeathBehaviorModuleData, m_clearanceGeometry ) },
		{ "ClearanceGeometryHeight", GeometryInfo::parseGeometryHeight, NULL, offsetof( ClearanceTestingSlowDeathBehaviorModuleData, m_clearanceGeometry ) },
		{ "ClearanceGeometryIsSmall", GeometryInfo::parseGeometryIsSmall, NULL, offsetof( ClearanceTestingSlowDeathBehaviorModuleData, m_clearanceGeometry ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
ClearanceTestingSlowDeathBehavior::ClearanceTestingSlowDeathBehavior( Thing *thing, const ModuleData* moduleData ) :
	SlowDeathBehavior( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
ClearanceTestingSlowDeathBehavior::~ClearanceTestingSlowDeathBehavior( void )
{
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void ClearanceTestingSlowDeathBehavior::crc( Xfer *xfer )
{
	SlowDeathBehavior::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void ClearanceTestingSlowDeathBehavior::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	SlowDeathBehavior::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void ClearanceTestingSlowDeathBehavior::loadPostProcess( void )
{
	SlowDeathBehavior::loadPostProcess();
}
