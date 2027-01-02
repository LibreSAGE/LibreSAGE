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

// FILE: W3DHordeModelDraw.h ///////////////////////////////////////////////////////////////////////
// Desc:   The model of a member of a horde
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _W3DHORDEMODELDRAW_H_
#define _W3DHORDEMODELDRAW_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "W3DScriptedModelDraw.h"

// The names of the members are guessed.

//-------------------------------------------------------------------------------------------------
/** How much the members of a horde may differ at a level of detail */
//-------------------------------------------------------------------------------------------------
struct LodOptions
{
	Bool allowMultipleModels;
	Int maxRandomTextures;
	Int maxRandomAnimations;
	Real maxAnimFrameDelta;
	Int randomStartFramePercent;
};

//-------------------------------------------------------------------------------------------------
class W3DHordeModelDrawModuleData : public W3DScriptedModelDrawModuleData
{
public:

	W3DHordeModelDrawModuleData();
	static void buildFieldParse( MultiIniFieldParse& p );

	enum { LOD_LOW, LOD_MEDIUM, LOD_HIGH, LOD_COUNT };
	LodOptions m_lodOptions[LOD_COUNT];

private:

	static void parseLodOptions( INI *ini, void *instance, void *store, const void *userData );

};

//-------------------------------------------------------------------------------------------------
/** The model of a member of a horde
		@todo only the fields are read */
//-------------------------------------------------------------------------------------------------
class W3DHordeModelDraw : public W3DScriptedModelDraw
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( W3DHordeModelDraw, "W3DHordeModelDraw" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( W3DHordeModelDraw, W3DHordeModelDrawModuleData )

public:

	W3DHordeModelDraw( Thing *thing, const ModuleData *moduleData );
	// virtual destructor prototype provided by memory pool declaration

};

#endif // _W3DHORDEMODELDRAW_H_
