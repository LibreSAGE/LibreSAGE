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

// FILE: W3DAptRenderer.h /////////////////////////////////////////////////////////////////////////
// Desc:   Draws the triangles of the movies of the user interface
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _W3DAPTRENDERER_H_
#define _W3DAPTRENDERER_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include <vector>

#include <Apt/Apt.h>
#include "Lib/BaseType.h"

class TextureClass;

//-------------------------------------------------------------------------------------------------
/** Collects the triangles of shapes, as long as they have the same texture and mask, and draws them
	* together. That the original has such batches is known from its log, and the names of the class, of
	* VertexFormat and of MAX_BUFFER_SIZE, too. The other names are guessed. */
//-------------------------------------------------------------------------------------------------
class W3DAptRenderer
{
public:

	struct VertexFormat
	{
		Real x, y;	///< pixels of the display
		Real u, v;
		UnsignedInt color;	///< ARGB
	};

	W3DAptRenderer( void );
	~W3DAptRenderer( void );

	void begin( Int width, Int height );	///< the size of the display
	void end( void );

	/// What is drawn next changes a mask, or is inside of the masks up to the depth (see AptDisplayList.cpp).
	void setMask( AptMaskRenderOperation operation, Int depth );
	/// FALSE if the next shapes cannot be seen, because there is no stencil buffer for the masks
	Bool isDrawing( void ) const;

	/** Draws triangles. The texture can be NULL. addedColor is added to that of the texture (only RGB). */
	void draw( TextureClass *texture, UnsignedInt addedColor, const std::vector<VertexFormat>& vertices );

	/// Draws what was collected, and sets the mask for drawing without this class, as the texts do.
	void flush( void );

private:

	enum { MAX_BUFFER_SIZE = 3000 };	///< in vertices, a multiple of 3. The value is guessed.

	void applyMask( void );

	std::vector<VertexFormat> m_vertexBuffer;
	TextureClass *m_texture;
	UnsignedInt m_addedColor;
	AptMaskRenderOperation m_maskOperation;
	Int m_maskDepth;
	Bool m_hasStencil;
	Bool m_stencilCleared;	///< since begin()
	Int m_width;
	Int m_height;
};

#endif // _W3DAPTRENDERER_H_
