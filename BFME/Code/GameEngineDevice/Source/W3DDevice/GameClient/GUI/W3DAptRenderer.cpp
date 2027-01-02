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

// FILE: W3DAptRenderer.cpp ///////////////////////////////////////////////////////////////////////
// Desc:   Draws the triangles of the movies of the user interface
//
// The masks are in the stencil buffer, as in the original. How they are drawn there is not known.
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "W3DDevice/GameClient/GUI/W3DAptRenderer.h"

#include "Common/Debug.h"
#include "WW3D2/dx8indexbuffer.h"
#include "WW3D2/dx8vertexbuffer.h"
#include "WW3D2/dx8wrapper.h"
#include "WW3D2/render2d.h"
#include "WW3D2/shader.h"
#include "WW3D2/texture.h"
#include "WW3D2/vertmaterial.h"
#include "WW3D2/ww3d.h"

static const unsigned ALL_COLORS = D3DCOLORWRITEENABLE_RED | D3DCOLORWRITEENABLE_GREEN | D3DCOLORWRITEENABLE_BLUE | D3DCOLORWRITEENABLE_ALPHA;

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
W3DAptRenderer::W3DAptRenderer( void ) :
	m_texture( NULL ),
	m_addedColor( 0 ),
	m_maskOperation( AptMaskRenderOperation_None ),
	m_maskDepth( 0 ),
	m_hasStencil( FALSE ),
	m_stencilCleared( FALSE ),
	m_width( 0 ),
	m_height( 0 )
{
	m_vertexBuffer.reserve( MAX_BUFFER_SIZE );
	DEBUG_LOG(( "Created W3DAptRenderer\n" ));
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
W3DAptRenderer::~W3DAptRenderer( void )
{
	DEBUG_LOG(( "Destroying W3DAptRenderer\n" ));
	REF_PTR_RELEASE( m_texture );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void W3DAptRenderer::begin( Int width, Int height )
{
	m_width = width;
	m_height = height;
	m_hasStencil = DX8Wrapper::Has_Stencil();
	m_stencilCleared = FALSE;
	m_maskOperation = AptMaskRenderOperation_None;
	m_maskDepth = 0;
	m_addedColor = 0;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void W3DAptRenderer::end( void )
{
	setMask( AptMaskRenderOperation_None, 0 );
	flush();
	REF_PTR_RELEASE( m_texture );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void W3DAptRenderer::setMask( AptMaskRenderOperation operation, Int depth )
{
	if( operation == m_maskOperation && depth == m_maskDepth )
		return;

	flush();
	m_maskOperation = operation;
	m_maskDepth = depth;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
Bool W3DAptRenderer::isDrawing( void ) const
{
	return m_hasStencil || m_maskOperation == AptMaskRenderOperation_None;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void W3DAptRenderer::draw( TextureClass *texture, UnsignedInt addedColor, const std::vector<VertexFormat>& vertices )
{
	if( !isDrawing() )
		return;

	if( texture != m_texture || addedColor != m_addedColor )
	{
		flush();
		REF_PTR_SET( m_texture, texture );
		m_addedColor = addedColor;
	}

	for( size_t i = 0; i < vertices.size(); ++i )
	{
		if( m_vertexBuffer.size() == MAX_BUFFER_SIZE )
			flush();
		m_vertexBuffer.push_back( vertices[ i ] );
	}
}

//-------------------------------------------------------------------------------------------------
/** The stencil buffer has the number of masks that a pixel is inside of. Each mask counts only once,
	* even if its shapes overlap, as its pixels have the depth of the mask only before it is drawn. */
//-------------------------------------------------------------------------------------------------
void W3DAptRenderer::applyMask( void )
{
	Bool isMask = m_maskOperation != AptMaskRenderOperation_None;
	DX8Wrapper::Set_DX8_Render_State( D3DRS_COLORWRITEENABLE, isMask ? 0 : ALL_COLORS );

	if( !m_hasStencil || (!isMask && m_maskDepth == 0) )
	{
		DX8Wrapper::Set_DX8_Render_State( D3DRS_STENCILENABLE, FALSE );
		return;
	}

	DX8Wrapper::Set_DX8_Render_State( D3DRS_STENCILMASK, 0xffffffff );
	DX8Wrapper::Set_DX8_Render_State( D3DRS_STENCILWRITEMASK, 0xffffffff );
	if( !m_stencilCleared )
	{
		// The shadows leave something in it.
		DX8CALL( Clear( 0, NULL, D3DCLEAR_STENCIL, 0, 1.0f, 0 ) );
		m_stencilCleared = TRUE;
	}

	unsigned reference = m_maskDepth;
	unsigned operation = D3DSTENCILOP_KEEP;
	if( m_maskOperation == AptMaskRenderOperation_Add )
	{
		operation = D3DSTENCILOP_INCRSAT;
	}
	else if( m_maskOperation == AptMaskRenderOperation_Subtract )
	{
		operation = D3DSTENCILOP_DECRSAT;
		++reference;
	}
	DX8Wrapper::Set_DX8_Render_State( D3DRS_STENCILENABLE, TRUE );
	DX8Wrapper::Set_DX8_Render_State( D3DRS_STENCILFUNC, D3DCMP_EQUAL );
	DX8Wrapper::Set_DX8_Render_State( D3DRS_STENCILREF, reference );
	DX8Wrapper::Set_DX8_Render_State( D3DRS_STENCILFAIL, D3DSTENCILOP_KEEP );
	DX8Wrapper::Set_DX8_Render_State( D3DRS_STENCILZFAIL, D3DSTENCILOP_KEEP );
	DX8Wrapper::Set_DX8_Render_State( D3DRS_STENCILPASS, operation );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void W3DAptRenderer::flush( void )
{
	applyMask();
	if( m_vertexBuffer.empty() )
		return;

	Matrix4x4 view, projection;
	Matrix4x4 identity( true );
	DX8Wrapper::Get_Transform( D3DTS_VIEW, view );
	DX8Wrapper::Get_Transform( D3DTS_PROJECTION, projection );

	D3DVIEWPORT8 viewport = { 0 };
	viewport.Width = m_width;
	viewport.Height = m_height;
	viewport.MaxZ = 1;
	DX8Wrapper::Set_Viewport( &viewport );

	DX8Wrapper::Set_Texture( 0, m_texture );
	VertexMaterialClass *material = VertexMaterialClass::Get_Preset( VertexMaterialClass::PRELIT_DIFFUSE );
	DX8Wrapper::Set_Material( material );
	REF_PTR_RELEASE( material );
	DX8Wrapper::Set_World_Identity();
	DX8Wrapper::Set_View_Identity();
	DX8Wrapper::Set_Transform( D3DTS_PROJECTION, identity );

	ShaderClass shader = Render2DClass::Get_Default_Shader();
	shader.Set_Cull_Mode( ShaderClass::CULL_MODE_DISABLE );	// movies mirror shapes
	if( m_texture == NULL )
		shader.Set_Texturing( ShaderClass::TEXTURING_DISABLE );
	DX8Wrapper::Set_Shader( shader );

	// As Render2DClass does it: a pixel of the texture is a pixel of the display.
	Real bias = WW3D::Is_Screen_UV_Biased() ? 0.5f : 0.0f;
	Int count = m_vertexBuffer.size();
	DynamicVBAccessClass vb( BUFFER_TYPE_DYNAMIC_DX8, dynamic_fvf_type, count );
	{
		DynamicVBAccessClass::WriteLockClass lock( &vb );
		VertexFormatXYZNDUV2 *vertex = lock.Get_Formatted_Vertex_Array();
		for( Int i = 0; i < count; ++i, ++vertex )
		{
			const VertexFormat& source = m_vertexBuffer[ i ];
			vertex->x = (source.x - bias) * 2.0f / m_width - 1.0f;
			vertex->y = 1.0f - (source.y - bias) * 2.0f / m_height;
			vertex->z = 0.0f;
			vertex->nx = 0.0f;
			vertex->ny = 0.0f;
			vertex->nz = 1.0f;
			vertex->diffuse = source.color;
			vertex->u1 = source.u;
			vertex->v1 = source.v;
			vertex->u2 = 0.0f;
			vertex->v2 = 0.0f;
		}
	}
	DynamicIBAccessClass ib( BUFFER_TYPE_DYNAMIC_DX8, count );
	{
		DynamicIBAccessClass::WriteLockClass lock( &ib );
		unsigned short *index = lock.Get_Index_Array();
		for( Int i = 0; i < count; ++i )
			index[ i ] = (unsigned short)i;
	}
	DX8Wrapper::Set_Vertex_Buffer( vb );
	DX8Wrapper::Set_Index_Buffer( ib, 0 );

	if( m_addedColor != 0 )
	{
		// The shader has no color that is added after the texture.
		DX8Wrapper::Apply_Render_State_Changes();
		DX8Wrapper::Set_DX8_Render_State( D3DRS_TEXTUREFACTOR, m_addedColor );
		DX8Wrapper::Set_DX8_Texture_Stage_State( 1, D3DTSS_COLORARG1, D3DTA_CURRENT );
		DX8Wrapper::Set_DX8_Texture_Stage_State( 1, D3DTSS_COLORARG2, D3DTA_TFACTOR );
		DX8Wrapper::Set_DX8_Texture_Stage_State( 1, D3DTSS_COLOROP, D3DTOP_ADD );
		DX8Wrapper::Set_DX8_Texture_Stage_State( 1, D3DTSS_ALPHAARG1, D3DTA_CURRENT );
		DX8Wrapper::Set_DX8_Texture_Stage_State( 1, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1 );
	}
	DX8Wrapper::Draw_Triangles( 0, count / 3, 0, count );
	if( m_addedColor != 0 )
		ShaderClass::Invalidate();

	DX8Wrapper::Set_Transform( D3DTS_VIEW, view );
	DX8Wrapper::Set_Transform( D3DTS_PROJECTION, projection );
	m_vertexBuffer.clear();
}
