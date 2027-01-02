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

// FILE: W3DHordeModelDraw.cpp /////////////////////////////////////////////////////////////////////
// Desc:   The model of a member of a horde
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "Common/Xfer.h"
#include "W3DHordeModelDraw.h"

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void W3DHordeModelDrawModuleData::parseLodOptions( INI *ini, void *instance, void * /*store*/, const void * /*userData*/ )
{
	static const FieldParse myFieldParse[] =
	{
		{ "AllowMultipleModels",	INI::parseBool,	NULL,	offsetof( LodOptions, allowMultipleModels ) },
		{ "MaxRandomTextures",	INI::parseInt,	NULL,	offsetof( LodOptions, maxRandomTextures ) },
		{ "MaxRandomAnimations",	INI::parseInt,	NULL,	offsetof( LodOptions, maxRandomAnimations ) },
		{ "MaxAnimFrameDelta",	INI::parseReal,	NULL,	offsetof( LodOptions, maxAnimFrameDelta ) },
		{ "RandomStartFramePercent",	INI::parseInt,	NULL,	offsetof( LodOptions, randomStartFramePercent ) },
		{ 0, 0, 0, 0 }
	};

	static const char *names[] = { "LOW", "MEDIUM", "HIGH", NULL };
	Int lod = INI::scanIndexList( ini->getNextToken(), names );

	W3DHordeModelDrawModuleData *self = (W3DHordeModelDrawModuleData *)instance;
	ini->initFromINI( &self->m_lodOptions[lod], myFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
W3DHordeModelDrawModuleData::W3DHordeModelDrawModuleData()
{
	static const LodOptions defaults[LOD_COUNT] =
	{
		{ FALSE, 1, 1, 15.0f, 0 },
		{ TRUE, 2, 2, 8.0f, 50 },
		{ TRUE, 999, 999, 0.5f, 100 }
	};
	for( Int i = 0; i < LOD_COUNT; ++i )
		m_lodOptions[i] = defaults[i];
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void W3DHordeModelDrawModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	W3DScriptedModelDrawModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "LodOptions",	parseLodOptions,	NULL,	0 },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
W3DHordeModelDraw::W3DHordeModelDraw( Thing *thing, const ModuleData *moduleData ) : W3DScriptedModelDraw( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
W3DHordeModelDraw::~W3DHordeModelDraw()
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void W3DHordeModelDraw::crc( Xfer *xfer )
{
	W3DScriptedModelDraw::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void W3DHordeModelDraw::xfer( Xfer *xfer )
{
	// version
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	W3DScriptedModelDraw::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void W3DHordeModelDraw::loadPostProcess( void )
{
	W3DScriptedModelDraw::loadPostProcess();
}
