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

// FILE: W3DQuadrupedDraw.h ////////////////////////////////////////////////////////////////////////
// Desc:   The model of an animal with four feet
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _W3DQUADRUPEDDRAW_H_
#define _W3DQUADRUPEDDRAW_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "W3DScriptedModelDraw.h"

// The names of the members are guessed.

//-------------------------------------------------------------------------------------------------
class W3DQuadrupedDrawModuleData : public W3DScriptedModelDrawModuleData
{
public:

	W3DQuadrupedDrawModuleData();
	static void buildFieldParse( MultiIniFieldParse& p );

	AsciiString m_leftFrontFootBoneName;
	AsciiString m_rightFrontFootBoneName;
	AsciiString m_leftRearFootBoneName;
	AsciiString m_rightRearFootBoneName;
};

//-------------------------------------------------------------------------------------------------
/** The model of an animal with four feet
		@todo only the fields are read */
//-------------------------------------------------------------------------------------------------
class W3DQuadrupedDraw : public W3DScriptedModelDraw
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( W3DQuadrupedDraw, "W3DQuadrupedDraw" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( W3DQuadrupedDraw, W3DQuadrupedDrawModuleData )

public:

	W3DQuadrupedDraw( Thing *thing, const ModuleData *moduleData );
	// virtual destructor prototype provided by memory pool declaration

};

#endif // _W3DQUADRUPEDDRAW_H_
