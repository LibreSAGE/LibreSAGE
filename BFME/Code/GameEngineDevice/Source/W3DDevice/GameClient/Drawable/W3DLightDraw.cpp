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

// FILE: W3DLightDraw.cpp //////////////////////////////////////////////////////////////////////////
// Desc:   A light that belongs to an object, such as that of a torch
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "Common/Xfer.h"
#include "W3DLightDraw.h"

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
W3DLightDrawModuleData::W3DLightDrawModuleData() :
	m_radius( 20.0f ),
	m_intensity( 1.0f ),
	m_flickerAmplitude( 0.0f ),
	m_flickerFrequency( 0.0f ),
	m_pulseAmplitude( 0.0f ),
	m_pulseFrequency( 0.0f )
{
	m_ambient.red = m_ambient.green = m_ambient.blue = 0.0f;
	m_diffuse = m_ambient;
	m_specular = m_ambient;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void W3DLightDrawModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	ModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "Ambient",	INI::parseRGBColor,	NULL,	offsetof( W3DLightDrawModuleData, m_ambient ) },
		{ "Diffuse",	INI::parseRGBColor,	NULL,	offsetof( W3DLightDrawModuleData, m_diffuse ) },
		{ "Specular",	INI::parseRGBColor,	NULL,	offsetof( W3DLightDrawModuleData, m_specular ) },
		{ "Radius",	INI::parseReal,	NULL,	offsetof( W3DLightDrawModuleData, m_radius ) },
		{ "Intensity",	INI::parseReal,	NULL,	offsetof( W3DLightDrawModuleData, m_intensity ) },
		{ "FlickerAmplitude",	INI::parseReal,	NULL,	offsetof( W3DLightDrawModuleData, m_flickerAmplitude ) },
		{ "FlickerFrequency",	INI::parseReal,	NULL,	offsetof( W3DLightDrawModuleData, m_flickerFrequency ) },
		{ "PulseAmplitude",	INI::parseReal,	NULL,	offsetof( W3DLightDrawModuleData, m_pulseAmplitude ) },
		{ "PulseFrequency",	INI::parseReal,	NULL,	offsetof( W3DLightDrawModuleData, m_pulseFrequency ) },
		{ "AttachToBoneInAnotherModule",	INI::parseAsciiString,	NULL,	offsetof( W3DLightDrawModuleData, m_attachToBoneInAnotherModule ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
W3DLightDraw::W3DLightDraw( Thing *thing, const ModuleData *moduleData ) : DrawModule( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
W3DLightDraw::~W3DLightDraw()
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void W3DLightDraw::crc( Xfer *xfer )
{
	DrawModule::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void W3DLightDraw::xfer( Xfer *xfer )
{
	// version
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	DrawModule::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void W3DLightDraw::loadPostProcess( void )
{
	DrawModule::loadPostProcess();
}
