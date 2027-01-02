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

// FILE: W3DBuffDraw.h /////////////////////////////////////////////////////////////////////////////
// Desc:   A model that shows an effect on a unit, see BuffNugget of FXList.ini
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _W3DBUFFDRAW_H_
#define _W3DBUFFDRAW_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "Common/DrawModule.h"

// The name of the module comes from the original, those of the files and the members are guessed.

//-------------------------------------------------------------------------------------------------
class W3DBuffDrawModuleData : public ModuleData
{
public:

	W3DBuffDrawModuleData();
	static void buildFieldParse( MultiIniFieldParse& p );

	AsciiString m_modelName;
	Bool m_preDraw;
};

//-------------------------------------------------------------------------------------------------
/** A model that shows an effect on a unit, see BuffNugget of FXList.ini
		@todo draw it. Only the fields are read */
//-------------------------------------------------------------------------------------------------
class W3DBuffDraw : public DrawModule
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( W3DBuffDraw, "W3DBuffDraw" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( W3DBuffDraw, W3DBuffDrawModuleData )

public:

	W3DBuffDraw( Thing *thing, const ModuleData *moduleData );
	// virtual destructor prototype provided by memory pool declaration

	virtual void doDrawModule( const Matrix3D *transformMtx ) { }
	virtual void setShadowsEnabled( Bool enable ) { }
	virtual void releaseShadows( void ) { }
	virtual void allocateShadows( void ) { }
	virtual void setFullyObscuredByShroud( Bool fullyObscured ) { }
	virtual void reactToTransformChange( const Matrix3D *oldMtx, const Coord3D *oldPos, Real oldAngle ) { }
	virtual void reactToGeometryChange() { }

};

#endif // _W3DBUFFDRAW_H_
