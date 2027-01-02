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

// FILE: W3DAptAux.h //////////////////////////////////////////////////////////////////////////////
// Desc:   What the Apt library needs from W3D: it loads and draws the movies of the user interface
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _W3DAPTAUX_H_
#define _W3DAPTAUX_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "GameClient/GUI/AptPlayer.h"

//-------------------------------------------------------------------------------------------------
/** For AptPlayer. The class is guessed, in the original these seem to be functions. There can only be
	* one, as the library calls functions without an object. */
//-------------------------------------------------------------------------------------------------
class W3DAptAux : public AptAuxInterface
{
public:
	W3DAptAux( void );
	virtual ~W3DAptAux( void );

	virtual void init( void );
	virtual void shutdown( void );
	virtual void preDraw( void );
	virtual void postDraw( void );
};

#endif // _W3DAPTAUX_H_
