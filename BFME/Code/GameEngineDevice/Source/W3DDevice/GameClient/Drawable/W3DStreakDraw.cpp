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

// FILE: W3DStreakDraw.cpp /////////////////////////////////////////////////////////////////////////
// Desc:   A streak behind a projectile
//         The name of the module comes from the original, that of this file is guessed.
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "Common/Xfer.h"
#include "W3DStreakDraw.h"

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
W3DStreakDrawModuleData::W3DStreakDrawModuleData() :
	m_length( 50.0f ),
	m_width( 0.5f ),
	m_numSegments( 5 )
{
	m_color.red = m_color.green = m_color.blue = 1.0f;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void W3DStreakDrawModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	ModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "Length",	INI::parseReal,	NULL,	offsetof( W3DStreakDrawModuleData, m_length ) },
		{ "Width",	INI::parseReal,	NULL,	offsetof( W3DStreakDrawModuleData, m_width ) },
		{ "Color",	INI::parseRGBColor,	NULL,	offsetof( W3DStreakDrawModuleData, m_color ) },
		{ "Texture",	INI::parseAsciiString,	NULL,	offsetof( W3DStreakDrawModuleData, m_textureName ) },
		{ "NumSegments",	INI::parseUnsignedInt,	NULL,	offsetof( W3DStreakDrawModuleData, m_numSegments ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
W3DStreakDraw::W3DStreakDraw( Thing *thing, const ModuleData *moduleData ) : DrawModule( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
W3DStreakDraw::~W3DStreakDraw()
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void W3DStreakDraw::crc( Xfer *xfer )
{
	DrawModule::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void W3DStreakDraw::xfer( Xfer *xfer )
{
	// version
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	DrawModule::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void W3DStreakDraw::loadPostProcess( void )
{
	DrawModule::loadPostProcess();
}
