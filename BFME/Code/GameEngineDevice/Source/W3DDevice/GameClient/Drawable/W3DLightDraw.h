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

// FILE: W3DLightDraw.h ////////////////////////////////////////////////////////////////////////////
// Desc:   A light that belongs to an object, such as that of a torch
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _W3DLIGHTDRAW_H_
#define _W3DLIGHTDRAW_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "Common/DrawModule.h"

// The names of the members are guessed.

//-------------------------------------------------------------------------------------------------
class W3DLightDrawModuleData : public ModuleData
{
public:

	W3DLightDrawModuleData();
	static void buildFieldParse( MultiIniFieldParse& p );

	RGBColor m_ambient;
	RGBColor m_diffuse;
	RGBColor m_specular;
	Real m_radius;
	Real m_intensity;
	Real m_flickerAmplitude;
	Real m_flickerFrequency;
	Real m_pulseAmplitude;
	Real m_pulseFrequency;
	AsciiString m_attachToBoneInAnotherModule;
};

//-------------------------------------------------------------------------------------------------
/** A light that belongs to an object, such as that of a torch
		@todo draw it. Only the fields are read */
//-------------------------------------------------------------------------------------------------
class W3DLightDraw : public DrawModule
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( W3DLightDraw, "W3DLightDraw" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( W3DLightDraw, W3DLightDrawModuleData )

public:

	W3DLightDraw( Thing *thing, const ModuleData *moduleData );
	// virtual destructor prototype provided by memory pool declaration

	virtual void doDrawModule( const Matrix3D *transformMtx ) { }
	virtual void setShadowsEnabled( Bool enable ) { }
	virtual void releaseShadows( void ) { }
	virtual void allocateShadows( void ) { }
	virtual void setFullyObscuredByShroud( Bool fullyObscured ) { }
	virtual void reactToTransformChange( const Matrix3D *oldMtx, const Coord3D *oldPos, Real oldAngle ) { }
	virtual void reactToGeometryChange() { }

};

#endif // _W3DLIGHTDRAW_H_
