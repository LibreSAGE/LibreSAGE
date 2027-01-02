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

// FILE: W3DFloorDraw.h ////////////////////////////////////////////////////////////////////////////
// Desc:   The floor below a building
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _W3DFLOORDRAW_H_
#define _W3DFLOORDRAW_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "Common/DrawModule.h"

// The name of the module comes from the original, those of the files and the members are guessed.

//-------------------------------------------------------------------------------------------------
class W3DFloorDrawModuleData : public ModuleData
{
public:

	W3DFloorDrawModuleData();
	static void buildFieldParse( MultiIniFieldParse& p );

	AsciiString m_modelName;
	Bool m_staticModelLODMode;
	Bool m_forceToBack;
	Bool m_startHidden;
	Real m_floorFadeRateOnObjectDeath;
};

//-------------------------------------------------------------------------------------------------
/** The floor below a building
		@todo draw it. Only the fields are read */
//-------------------------------------------------------------------------------------------------
class W3DFloorDraw : public DrawModule
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( W3DFloorDraw, "W3DFloorDraw" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( W3DFloorDraw, W3DFloorDrawModuleData )

public:

	W3DFloorDraw( Thing *thing, const ModuleData *moduleData );
	// virtual destructor prototype provided by memory pool declaration

	virtual void doDrawModule( const Matrix3D *transformMtx ) { }
	virtual void setShadowsEnabled( Bool enable ) { }
	virtual void releaseShadows( void ) { }
	virtual void allocateShadows( void ) { }
	virtual void setFullyObscuredByShroud( Bool fullyObscured ) { }
	virtual void reactToTransformChange( const Matrix3D *oldMtx, const Coord3D *oldPos, Real oldAngle ) { }
	virtual void reactToGeometryChange() { }

};

#endif // _W3DFLOORDRAW_H_
