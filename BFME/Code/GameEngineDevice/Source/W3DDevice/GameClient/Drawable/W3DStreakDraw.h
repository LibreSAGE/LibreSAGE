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

// FILE: W3DStreakDraw.h ///////////////////////////////////////////////////////////////////////////
// Desc:   A streak behind a projectile
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _W3DSTREAKDRAW_H_
#define _W3DSTREAKDRAW_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "Common/DrawModule.h"

// The name of the module comes from the original, those of the files and the members are guessed.

//-------------------------------------------------------------------------------------------------
class W3DStreakDrawModuleData : public ModuleData
{
public:

	W3DStreakDrawModuleData();
	static void buildFieldParse( MultiIniFieldParse& p );

	Real m_length;
	Real m_width;
	RGBColor m_color;
	UnsignedInt m_numSegments;
	AsciiString m_textureName;
};

//-------------------------------------------------------------------------------------------------
/** A streak behind a projectile
		@todo draw it. Only the fields are read */
//-------------------------------------------------------------------------------------------------
class W3DStreakDraw : public DrawModule
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( W3DStreakDraw, "W3DStreakDraw" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( W3DStreakDraw, W3DStreakDrawModuleData )

public:

	W3DStreakDraw( Thing *thing, const ModuleData *moduleData );
	// virtual destructor prototype provided by memory pool declaration

	virtual void doDrawModule( const Matrix3D *transformMtx ) { }
	virtual void setShadowsEnabled( Bool enable ) { }
	virtual void releaseShadows( void ) { }
	virtual void allocateShadows( void ) { }
	virtual void setFullyObscuredByShroud( Bool fullyObscured ) { }
	virtual void reactToTransformChange( const Matrix3D *oldMtx, const Coord3D *oldPos, Real oldAngle ) { }
	virtual void reactToGeometryChange() { }

};

#endif // _W3DSTREAKDRAW_H_
