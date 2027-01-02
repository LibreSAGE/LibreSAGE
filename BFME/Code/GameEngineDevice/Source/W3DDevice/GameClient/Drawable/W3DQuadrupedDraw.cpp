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

// FILE: W3DQuadrupedDraw.cpp //////////////////////////////////////////////////////////////////////
// Desc:   The model of an animal with four feet
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "Common/Xfer.h"
#include "W3DQuadrupedDraw.h"

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
W3DQuadrupedDrawModuleData::W3DQuadrupedDrawModuleData()
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void W3DQuadrupedDrawModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	W3DScriptedModelDrawModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "LeftFrontFootBone",	INI::parseAsciiString,	NULL,	offsetof( W3DQuadrupedDrawModuleData, m_leftFrontFootBoneName ) },
		{ "RightFrontFootBone",	INI::parseAsciiString,	NULL,	offsetof( W3DQuadrupedDrawModuleData, m_rightFrontFootBoneName ) },
		{ "LeftRearFootBone",	INI::parseAsciiString,	NULL,	offsetof( W3DQuadrupedDrawModuleData, m_leftRearFootBoneName ) },
		{ "RightRearFootBone",	INI::parseAsciiString,	NULL,	offsetof( W3DQuadrupedDrawModuleData, m_rightRearFootBoneName ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
W3DQuadrupedDraw::W3DQuadrupedDraw( Thing *thing, const ModuleData *moduleData ) : W3DScriptedModelDraw( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
W3DQuadrupedDraw::~W3DQuadrupedDraw()
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void W3DQuadrupedDraw::crc( Xfer *xfer )
{
	W3DScriptedModelDraw::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void W3DQuadrupedDraw::xfer( Xfer *xfer )
{
	// version
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	W3DScriptedModelDraw::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void W3DQuadrupedDraw::loadPostProcess( void )
{
	W3DScriptedModelDraw::loadPostProcess();
}
