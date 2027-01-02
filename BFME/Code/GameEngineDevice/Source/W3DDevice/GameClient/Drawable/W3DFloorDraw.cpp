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

// FILE: W3DFloorDraw.cpp //////////////////////////////////////////////////////////////////////////
// Desc:   The floor below a building
//         The name of the module comes from the original, that of this file is guessed.
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "Common/Xfer.h"
#include "W3DFloorDraw.h"

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
W3DFloorDrawModuleData::W3DFloorDrawModuleData() :
	m_staticModelLODMode( FALSE ),
	m_forceToBack( FALSE ),
	m_startHidden( FALSE ),
	m_floorFadeRateOnObjectDeath( 0.0f )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void W3DFloorDrawModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	ModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "ModelName",	INI::parseAsciiString,	NULL,	offsetof( W3DFloorDrawModuleData, m_modelName ) },
		{ "StaticModelLODMode",	INI::parseBool,	NULL,	offsetof( W3DFloorDrawModuleData, m_staticModelLODMode ) },
		{ "ForceToBack",	INI::parseBool,	NULL,	offsetof( W3DFloorDrawModuleData, m_forceToBack ) },
		{ "StartHidden",	INI::parseBool,	NULL,	offsetof( W3DFloorDrawModuleData, m_startHidden ) },
		{ "FloorFadeRateOnObjectDeath",	INI::parseReal,	NULL,	offsetof( W3DFloorDrawModuleData, m_floorFadeRateOnObjectDeath ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
W3DFloorDraw::W3DFloorDraw( Thing *thing, const ModuleData *moduleData ) : DrawModule( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
W3DFloorDraw::~W3DFloorDraw()
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void W3DFloorDraw::crc( Xfer *xfer )
{
	DrawModule::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void W3DFloorDraw::xfer( Xfer *xfer )
{
	// version
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	DrawModule::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void W3DFloorDraw::loadPostProcess( void )
{
	DrawModule::loadPostProcess();
}
