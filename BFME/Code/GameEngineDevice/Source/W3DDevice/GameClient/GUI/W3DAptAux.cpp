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

// FILE: W3DAptAux.cpp ////////////////////////////////////////////////////////////////////////////
// Desc:   What the Apt library needs from W3D: it loads and draws the movies of the user interface
//
// A movie consists of these files:
//
//	QuitMenu.apt, QuitMenu.const			for the library
//	QuitMenu.dat											the textures, see W3DAptAnimation::parseTextures()
//	QuitMenu_geometry/19.ru						the shapes, see AptShapeContainer::parse()
//	Art/Textures/apt_QuitMenu_33.tga
//
// What the functions of gAptFuncs do is derived from worldbuilder.exe, which sets them in the same
// order. These names are in its assertions and log: TransformColor, aptMatrixMul, AllocateString,
// DeAllocateString, AptShapeContainerRender, DisplayStringRender, CustomControlRender, getRenderRegion,
// m_matrixScaled, m_displayString and s_renderer. The other names are guessed.
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include <map>
#include <sstream>
#include <string>
#include <vector>

#include <Apt/Apt.h>
#include <Apt/AptValueFactory.h>

#include "W3DDevice/GameClient/GUI/W3DAptAux.h"

#include "Common/File.h"
#include "Common/FileSystem.h"
#include "GameClient/Color.h"
#include "GameClient/DisplayString.h"
#include "GameClient/DisplayStringManager.h"
#include "GameClient/GameFont.h"
#include "W3DDevice/GameClient/GUI/W3DAptRenderer.h"
#include "WW3D2/assetmgr.h"
#include "WW3D2/texture.h"
#include "WW3D2/ww3d.h"

///////////////////////////////////////////////////////////////////////////////////////////////////
// PRIVATE TYPES //////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

//-------------------------------------------------------------------------------------------------
/** A texture of a movie, which others can import */
//-------------------------------------------------------------------------------------------------
struct AptTexture
{
	AptTexture( void ) : m_texture( NULL ), m_width( 1 ), m_height( 1 ) { }
	~AptTexture( void ) { REF_PTR_RELEASE( m_texture ); }

	void set( TextureClass *texture )
	{
		REF_PTR_SET( m_texture, texture );
		m_width = texture ? max( texture->Get_Width(), 1 ) : 1;
		m_height = texture ? max( texture->Get_Height(), 1 ) : 1;
	}

	TextureClass *m_texture;
	Int m_width;
	Int m_height;

private:
	AptTexture( const AptTexture& );
	AptTexture& operator=( const AptTexture& );
};

//-------------------------------------------------------------------------------------------------
/** A part of a shape: triangles with the same color or texture, or lines */
//-------------------------------------------------------------------------------------------------
struct AptShape
{
	enum { NO_TEXTURE = -1 };

	AptShape( void ) : m_isLine( FALSE ), m_lineWidth( 0.0f ), m_color( 0 ), m_texture( NO_TEXTURE )
	{
		memset( &m_textureMatrix, 0, sizeof( m_textureMatrix ) );
	}

	Bool m_isLine;
	Real m_lineWidth;
	UnsignedInt m_color;					///< ARGB
	Int m_texture;								///< its number in the movie
	AptMatrix m_textureMatrix;		///< from the shape to the pixels of the texture
	std::vector<Coord2D> m_points;	///< 3 for each triangle, 2 for each line
};

class W3DAptAnimation;

//-------------------------------------------------------------------------------------------------
/** A "rendering unit" of the library, a .ru file */
//-------------------------------------------------------------------------------------------------
class AptShapeContainer
{
public:
	AptShapeContainer( W3DAptAnimation *animation ) : m_animation( animation ) { }

	Bool parse( const std::string& text, const char *filename );

	W3DAptAnimation *m_animation;
	std::vector<AptShape> m_shapes;
};

//-------------------------------------------------------------------------------------------------
/** A movie. It is what the library calls the user data of an animation. */
//-------------------------------------------------------------------------------------------------
class W3DAptAnimation
{
public:
	W3DAptAnimation( const char *name ) : m_name( name ), m_data( NULL ) { }
	~W3DAptAnimation( void );

	Bool load( char **constants );
	AptTexture *loadTexture( Int id );
	void bindTexture( Int id, const AptTexture *texture );
	const AptTexture *findTexture( Int id ) const;
	AptShapeContainer *loadShapes( Int id );

	char *m_data;		///< the .apt file, which the library uses in place

private:
	typedef std::map<Int, AptTexture *> TextureMap;

	void parseTextures( const std::string& text );

	AsciiString m_name;
	std::map<Int, Int> m_sharedTextures;	///< textures that are a part of another one
	TextureMap m_textures;
	std::map<Int, AptShapeContainer *> m_shapes;
};

//-------------------------------------------------------------------------------------------------
/** A text field */
//-------------------------------------------------------------------------------------------------
struct AptText
{
	AptText( void ) : m_displayString( NULL ) { }
	~AptText( void )
	{
		if( m_displayString && TheDisplayStringManager )
			TheDisplayStringManager->freeDisplayString( m_displayString );
	}

	DisplayString *m_displayString;
	AsciiString m_font;
	Bool m_bold;
	Real m_fontHeight;
	UnsignedInt m_color;	///< ARGB
	AptStringAlignment m_alignment;
	Bool m_wordWrap;
	Bool m_centerVertically;
	Bool m_dropShadow;
	Real m_x0, m_y0, m_x1, m_y1;
};

///////////////////////////////////////////////////////////////////////////////////////////////////
// PRIVATE DATA ///////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

static W3DAptRenderer *s_renderer = NULL;

static AptMatrix m_matrixScaled = { 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f };	///< from the shape to the display
static AptCXForm s_colorTransform;

/// From the size of the movies to that of the display
static Real s_scaleX = 1.0f;
static Real s_scaleY = 1.0f;

/// Space around a text, for fields that get the size of their text (guessed).
static const Real TEXT_BORDER = 2.0f;

///////////////////////////////////////////////////////////////////////////////////////////////////
// PRIVATE FUNCTIONS //////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

//-------------------------------------------------------------------------------------------------
/** Returns NULL if there is no such file. The caller has to delete[] the data. */
//-------------------------------------------------------------------------------------------------
static char *readFile( const char *filename, Int *size )
{
	File *file = TheFileSystem->openFile( filename, File::READ | File::BINARY );
	if( file == NULL )
		return NULL;

	*size = file->size();
	return file->readEntireAndClose();
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
static Bool readText( const char *filename, std::string *text )
{
	Int size = 0;
	char *data = readFile( filename, &size );
	if( data == NULL )
		return FALSE;

	text->assign( data, size );
	delete [] data;
	return TRUE;
}

//-------------------------------------------------------------------------------------------------
/** out = first, then second */
//-------------------------------------------------------------------------------------------------
static void aptMatrixMul( AptMatrix& out, const AptMatrix& first, const AptMatrix& second )
{
	DEBUG_ASSERTCRASH( &out != &first && &out != &second, ("The result cannot be one of the matrices\n") );
	out.a = first.a * second.a + first.b * second.c;
	out.b = first.a * second.b + first.b * second.d;
	out.c = first.c * second.a + first.d * second.c;
	out.d = first.c * second.b + first.d * second.d;
	out.tx = first.tx * second.a + first.ty * second.c + second.tx;
	out.ty = first.tx * second.b + first.ty * second.d + second.ty;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
static Coord2D transformPoint( const AptMatrix& matrix, Real x, Real y )
{
	Coord2D point;
	point.x = x * matrix.a + y * matrix.c + matrix.tx;
	point.y = x * matrix.b + y * matrix.d + matrix.ty;
	return point;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
static UnsignedInt makeColor( Int alpha, Int red, Int green, Int blue )
{
	return (min( alpha, 255 ) << 24) | (min( red, 255 ) << 16) | (min( green, 255 ) << 8) | min( blue, 255 );
}

//-------------------------------------------------------------------------------------------------
/** The color with the transformation of the library. With "added", the color is for a texture, so what
	* is added has to wait until after the texture. */
//-------------------------------------------------------------------------------------------------
static UnsignedInt TransformColor( UnsignedInt color, UnsignedInt *added = NULL )
{
	const AptColorHelperScale& scale = s_colorTransform.scale;
	const AptColorHelperTranslate& translate = s_colorTransform.translate;

	Int alpha = (color >> 24) * scale.GetA() / 255 + translate.GetA();
	Int red = ((color >> 16) & 0xFF) * scale.GetR() / 255;
	Int green = ((color >> 8) & 0xFF) * scale.GetG() / 255;
	Int blue = (color & 0xFF) * scale.GetB() / 255;
	if( added )
	{
		*added = makeColor( 0, translate.GetR(), translate.GetG(), translate.GetB() );
		return makeColor( alpha, red, green, blue );
	}
	return makeColor( alpha, red + translate.GetR(), green + translate.GetG(), blue + translate.GetB() );
}

//-------------------------------------------------------------------------------------------------
/** The lines of a .ru file, with numbers that are separated by colons:
	*
	*		c																						a new container. Each file has one.
	*		s s:r:g:b:a																	a new shape with a color
	*		s l:width:r:g:b:a														a new shape of lines
	*		s tc:r:g:b:a:texture:a:b:c:d:tx:ty					a new shape with a texture, and the matrix for it
	*		t x0:y0:x1:y1:x2:y2													a triangle
	*		l x0:y0:x1:y1																a line
	*/
//-------------------------------------------------------------------------------------------------
Bool AptShapeContainer::parse( const std::string& text, const char *filename )
{
	std::istringstream lines( text );
	std::string line;
	while( std::getline( lines, line ) )
	{
		const char *s = line.c_str();
		if( s[ 0 ] == 'c' || s[ 0 ] == '\r' || s[ 0 ] == 0 )
			continue;

		Real n[ 6 ];
		Int r, g, b, a;
		AptShape shape;
		if( sscanf( s, "s s:%d:%d:%d:%d", &r, &g, &b, &a ) == 4 )
		{
			shape.m_color = makeColor( a, r, g, b );
			m_shapes.push_back( shape );
		}
		else if( sscanf( s, "s l:%f:%d:%d:%d:%d", &shape.m_lineWidth, &r, &g, &b, &a ) == 5 )
		{
			shape.m_isLine = TRUE;
			shape.m_color = makeColor( a, r, g, b );
			m_shapes.push_back( shape );
		}
		else if( sscanf( s, "s tc:%d:%d:%d:%d:%d:%f:%f:%f:%f:%f:%f", &r, &g, &b, &a, &shape.m_texture,
							&shape.m_textureMatrix.a, &shape.m_textureMatrix.b, &shape.m_textureMatrix.c,
							&shape.m_textureMatrix.d, &shape.m_textureMatrix.tx, &shape.m_textureMatrix.ty ) == 11 )
		{
			shape.m_color = makeColor( a, r, g, b );
			m_shapes.push_back( shape );
		}
		else if( !m_shapes.empty() && !m_shapes.back().m_isLine
							&& sscanf( s, "t %f:%f:%f:%f:%f:%f", &n[ 0 ], &n[ 1 ], &n[ 2 ], &n[ 3 ], &n[ 4 ], &n[ 5 ] ) == 6 )
		{
			for( Int i = 0; i < 6; i += 2 )
			{
				Coord2D point = { n[ i ], n[ i + 1 ] };
				m_shapes.back().m_points.push_back( point );
			}
		}
		else if( !m_shapes.empty() && m_shapes.back().m_isLine
							&& sscanf( s, "l %f:%f:%f:%f", &n[ 0 ], &n[ 1 ], &n[ 2 ], &n[ 3 ] ) == 4 )
		{
			for( Int i = 0; i < 4; i += 2 )
			{
				Coord2D point = { n[ i ], n[ i + 1 ] };
				m_shapes.back().m_points.push_back( point );
			}
		}
		else
		{
			DEBUG_CRASH(( "%s: File has bad format. '%s'\n", filename, s ));
			return FALSE;
		}
	}
	return TRUE;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
W3DAptAnimation::~W3DAptAnimation( void )
{
	for( TextureMap::iterator texture = m_textures.begin(); texture != m_textures.end(); ++texture )
		delete texture->second;
	for( std::map<Int, AptShapeContainer *>::iterator shape = m_shapes.begin(); shape != m_shapes.end(); ++shape )
		delete shape->second;
	delete [] m_data;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
Bool W3DAptAnimation::load( char **constants )
{
	AsciiString filename;
	Int size = 0;
	filename.format( "%s.const", m_name.str() );
	*constants = readFile( filename.str(), &size );
	if( *constants == NULL )
		return FALSE;

	filename.format( "%s.apt", m_name.str() );
	m_data = readFile( filename.str(), &size );
	if( m_data == NULL )
	{
		delete [] *constants;
		*constants = NULL;
		return FALSE;
	}

	// Movies without textures have none.
	std::string text;
	filename.format( "%s.dat", m_name.str() );
	if( readText( filename.str(), &text ) )
		parseTextures( text );
	return TRUE;
}

//-------------------------------------------------------------------------------------------------
/** The lines of a .dat file:
	*
	*		; a comment
	*		38->1										texture 38 is a part of texture 1, and the shapes already have the
	*														coordinates for that
	*		119=0 0 154 39					the position and size of the picture in the texture
	*		33=218 39 (256 64)			its size, and that of the texture
	*
	* The sizes are not needed, as the matrix of the shape leads to pixels of the texture. */
//-------------------------------------------------------------------------------------------------
void W3DAptAnimation::parseTextures( const std::string& text )
{
	std::istringstream lines( text );
	std::string line;
	while( std::getline( lines, line ) )
	{
		Int from, to;
		if( sscanf( line.c_str(), "%d->%d", &from, &to ) == 2 )
			m_sharedTextures[ from ] = to;
	}
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
AptTexture *W3DAptAnimation::loadTexture( Int id )
{
	AptTexture *&texture = m_textures[ id ];
	if( texture )
		return texture;
	texture = new AptTexture;

	std::map<Int, Int>::const_iterator shared = m_sharedTextures.find( id );
	AsciiString filename;
	filename.format( "apt_%s_%d.tga", m_name.str(), shared != m_sharedTextures.end() ? shared->second : id );

	WW3DAssetManager *assets = WW3DAssetManager::Get_Instance();
	TextureClass *w3dTexture = assets ? assets->Get_Texture( filename.str(), MIP_LEVELS_1, WW3D_FORMAT_UNKNOWN, false, TextureBaseClass::TEX_REGULAR, false ) : NULL;
	DEBUG_ASSERTCRASH( w3dTexture, ("Unable to find image:%s\n", filename.str()) );
	if( w3dTexture )
	{
		w3dTexture->Get_Filter().Set_U_Addr_Mode( TextureFilterClass::TEXTURE_ADDRESS_CLAMP );
		w3dTexture->Get_Filter().Set_V_Addr_Mode( TextureFilterClass::TEXTURE_ADDRESS_CLAMP );
		w3dTexture->Init();	// the size is not known before
		texture->set( w3dTexture );
		REF_PTR_RELEASE( w3dTexture );
	}
	return texture;
}

//-------------------------------------------------------------------------------------------------
/** Shapes that use texture "id" get the one of another movie. The library also calls this for the
	* movie's own textures. */
//-------------------------------------------------------------------------------------------------
void W3DAptAnimation::bindTexture( Int id, const AptTexture *source )
{
	AptTexture *&texture = m_textures[ id ];
	if( texture == source )
		return;
	if( texture == NULL )
		texture = new AptTexture;
	texture->set( source ? source->m_texture : NULL );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
const AptTexture *W3DAptAnimation::findTexture( Int id ) const
{
	TextureMap::const_iterator texture = m_textures.find( id );
	return texture != m_textures.end() ? texture->second : NULL;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
AptShapeContainer *W3DAptAnimation::loadShapes( Int id )
{
	AptShapeContainer *&shapes = m_shapes[ id ];
	if( shapes )
		return shapes;
	shapes = new AptShapeContainer( this );

	AsciiString filename;
	filename.format( "%s_geometry/%d.ru", m_name.str(), id );
	std::string text;
	if( readText( filename.str(), &text ) )
	{
		shapes->parse( text, filename.str() );
	}
	else
	{
		DEBUG_CRASH(( "Unable to find the shapes:%s\n", filename.str() ));
	}
	return shapes;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
static void addVertex( std::vector<W3DAptRenderer::VertexFormat>& vertices, const Coord2D& position, UnsignedInt color )
{
	W3DAptRenderer::VertexFormat vertex = { position.x, position.y, 0.0f, 0.0f, color };
	vertices.push_back( vertex );
}

//-------------------------------------------------------------------------------------------------
/** A line has at least the width of a pixel */
//-------------------------------------------------------------------------------------------------
static void addLines( std::vector<W3DAptRenderer::VertexFormat>& vertices, const AptShape& shape, UnsignedInt color )
{
	Real scale = sqrtf( fabsf( m_matrixScaled.a * m_matrixScaled.d - m_matrixScaled.b * m_matrixScaled.c ) );
	Real halfWidth = max( shape.m_lineWidth * scale, 1.0f ) * 0.5f;
	for( size_t i = 0; i + 1 < shape.m_points.size(); i += 2 )
	{
		Coord2D from = transformPoint( m_matrixScaled, shape.m_points[ i ].x, shape.m_points[ i ].y );
		Coord2D to = transformPoint( m_matrixScaled, shape.m_points[ i + 1 ].x, shape.m_points[ i + 1 ].y );
		Real x = to.x - from.x;
		Real y = to.y - from.y;
		Real length = sqrtf( x * x + y * y );
		if( length == 0.0f )
			continue;

		x *= halfWidth / length;
		y *= halfWidth / length;
		Coord2D corners[ 4 ] =
		{
			{ from.x - y, from.y + x },
			{ from.x + y, from.y - x },
			{ to.x + y, to.y - x },
			{ to.x - y, to.y + x }
		};
		addVertex( vertices, corners[ 0 ], color );
		addVertex( vertices, corners[ 1 ], color );
		addVertex( vertices, corners[ 2 ], color );
		addVertex( vertices, corners[ 0 ], color );
		addVertex( vertices, corners[ 2 ], color );
		addVertex( vertices, corners[ 3 ], color );
	}
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
static void AptShapeContainerRender( const AptShapeContainer& shapes, AptMaskRenderOperation maskOperation, Int maskDepth )
{
	s_renderer->setMask( maskOperation, maskDepth );

	std::vector<W3DAptRenderer::VertexFormat> vertices;
	for( size_t i = 0; i < shapes.m_shapes.size(); ++i )
	{
		const AptShape& shape = shapes.m_shapes[ i ];
		// A mask is the outline of its shapes, whatever their colors are.
		Bool isMask = maskOperation != AptMaskRenderOperation_None;
		Bool isTextured = shape.m_texture != AptShape::NO_TEXTURE && !isMask;

		UnsignedInt added = 0;
		UnsignedInt color = TransformColor( shape.m_color, isTextured ? &added : NULL );
		if( !isMask && (color >> 24) == 0 )
			continue;

		vertices.clear();
		if( shape.m_isLine )
		{
			addLines( vertices, shape, color );
			s_renderer->draw( NULL, 0, vertices );
			continue;
		}

		for( size_t j = 0; j < shape.m_points.size(); ++j )
			addVertex( vertices, transformPoint( m_matrixScaled, shape.m_points[ j ].x, shape.m_points[ j ].y ), color );

		TextureClass *texture = NULL;
		if( isTextured )
		{
			const AptTexture *aptTexture = shapes.m_animation->findTexture( shape.m_texture );
			if( aptTexture == NULL || aptTexture->m_texture == NULL )
				continue;
			texture = aptTexture->m_texture;
			for( size_t j = 0; j < shape.m_points.size(); ++j )
			{
				Coord2D pixel = transformPoint( shape.m_textureMatrix, shape.m_points[ j ].x, shape.m_points[ j ].y );
				vertices[ j ].u = pixel.x / aptTexture->m_width;
				vertices[ j ].v = pixel.y / aptTexture->m_height;
			}
		}
		s_renderer->draw( texture, added, vertices );
	}
}

//-------------------------------------------------------------------------------------------------
/** Where the shape is on the display */
//-------------------------------------------------------------------------------------------------
static IRegion2D getRenderRegion( const AptShapeContainer& shapes )
{
	IRegion2D region;
	region.lo.x = region.lo.y = region.hi.x = region.hi.y = 0;
	Bool isFirst = TRUE;
	for( size_t i = 0; i < shapes.m_shapes.size(); ++i )
	{
		const std::vector<Coord2D>& points = shapes.m_shapes[ i ].m_points;
		for( size_t j = 0; j < points.size(); ++j )
		{
			Coord2D point = transformPoint( m_matrixScaled, points[ j ].x, points[ j ].y );
			Int x = (Int)floorf( point.x + 0.5f );
			Int y = (Int)floorf( point.y + 0.5f );
			region.lo.x = isFirst ? x : min( region.lo.x, x );
			region.lo.y = isFirst ? y : min( region.lo.y, y );
			region.hi.x = isFirst ? x : max( region.hi.x, x );
			region.hi.y = isFirst ? y : max( region.hi.y, y );
			isFirst = FALSE;
		}
	}
	return region;
}

//-------------------------------------------------------------------------------------------------
/** Sets the font for a height in pixels of the display. FALSE if there is none. */
//-------------------------------------------------------------------------------------------------
static Bool setTextFont( AptText *text, Real pixels )
{
	if( text->m_displayString == NULL || TheFontLibrary == NULL )
		return FALSE;

	// The fonts of the engine have a size in points, for 96 pixels per inch.
	Int pointSize = max( (Int)floorf( pixels * 72.0f / 96.0f + 0.5f ), 1 );
	GameFont *font = TheFontLibrary->getFont( text->m_font, min( pointSize, 100 ), text->m_bold );
	if( font == NULL )
		return FALSE;
	text->m_displayString->setFont( font );
	return TRUE;
}

//-------------------------------------------------------------------------------------------------
/** @todo the scrolling of long texts and rotated texts are missing. The original also makes texts
	* narrower that are wider than their field. */
//-------------------------------------------------------------------------------------------------
static void DisplayStringRender( AptText *text )
{
	Real scaleX = sqrtf( m_matrixScaled.a * m_matrixScaled.a + m_matrixScaled.b * m_matrixScaled.b );
	Real scaleY = sqrtf( m_matrixScaled.c * m_matrixScaled.c + m_matrixScaled.d * m_matrixScaled.d );
	UnsignedInt color = TransformColor( text->m_color );
	if( (color >> 24) == 0 || scaleX == 0.0f || scaleY == 0.0f || !setTextFont( text, text->m_fontHeight * scaleY ) )
		return;

	Coord2D position = transformPoint( m_matrixScaled, text->m_x0, text->m_y0 );
	Int boxWidth = (Int)((text->m_x1 - text->m_x0) * scaleX + 0.5f);
	text->m_displayString->setWordWrap( text->m_wordWrap ? boxWidth : 0 );
	text->m_displayString->setWordWrapCentered( text->m_wordWrap && text->m_alignment == AptStringAlignment_Center );

	Int width = 0, height = 0;
	text->m_displayString->getSize( &width, &height );
	if( text->m_alignment == AptStringAlignment_Center )
		position.x += (boxWidth - width) * 0.5f;
	else if( text->m_alignment == AptStringAlignment_Right )
		position.x += boxWidth - width;
	if( text->m_centerVertically )
		position.y += ((text->m_y1 - text->m_y0) * scaleY - height) * 0.5f;

	text->m_displayString->draw( (Int)floorf( position.x + 0.5f ), (Int)floorf( position.y + 0.5f ),
		GameMakeColor( (color >> 16) & 0xFF, (color >> 8) & 0xFF, color & 0xFF, color >> 24 ), GameMakeColor( 0, 0, 0, text->m_dropShadow ? color >> 24 : 0 ) );
}

///////////////////////////////////////////////////////////////////////////////////////////////////
// THE FUNCTIONS THAT THE LIBRARY CALLS ///////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

static void *memAlloc( size_t size ) { return malloc( size ); }
static void memFree( void *data ) { free( data ); }

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
static void assertFail( const char *expression, const char *file, unsigned int line )
{
	DEBUG_CRASH(( "%s:%d: %s\n", file, line, expression ));
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
static void debugPrint( const char *format, ... )
{
#ifdef DEBUG_LOGGING
	char text[ 4096 ];
	va_list args;
	va_start( args, format );
	_vsnprintf( text, sizeof( text ), format, args );
	va_end( args );
	text[ sizeof( text ) - 1 ] = 0;
	DEBUG_LOG(( "%s", text ));
#endif
}

/// The movies are drawn over the game, so their background is not needed.
static void setBackgroundColour( unsigned int ) { }
static void debugAddSavedInput( AptSavedInputRecord *, int ) { }
static void debugSetScreenGrabPending( const char * ) { }

//-------------------------------------------------------------------------------------------------
/** Loads the files at once */
//-------------------------------------------------------------------------------------------------
static void w3dLoadAnimation( const char *name, AptFilePtr file )
{
	DEBUG_LOG(( "w3dLoadAnimation(%s)\n", name ));
	W3DAptAnimation *animation = new W3DAptAnimation( name );
	char *constants = NULL;
	if( !animation->load( &constants ) )
	{
		DEBUG_CRASH(( "Unable to load the movie %s\n", name ));
		delete animation;
		return;
	}
	AptCompleteAnimationAsyncLoad( file, animation->m_data, constants, animation );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
static void w3dFreeAnimation( void *userData ) { delete (W3DAptAnimation *)userData; }
static void freeConstantTable( void *constants ) { delete [] (char *)constants; }

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
static void command( const char *command, const char *params )
{
	TheAptPlayer->OnCommand( command, params );
}

/// None of the movies loads or sends variables.
static AptValue *loadVariables( const char * ) { return NULL; }
static void sendVariables( const char *, const char *, const char *, const char *, int ) { }

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
static void setExternVariable( const char *name, const char *value )
{
	TheAptPlayer->SetExtern( name, value );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
static AptValue *getExternVariable( const char *name )
{
	return AptValueFactory::CreateString( TheAptPlayer->GetExtern( name ).str() );
}

//-------------------------------------------------------------------------------------------------
/** A text that starts with $ is a label in the file of the texts: $Pause is APT:Pause, and $GUI:Color is
	* GUI:Color. Any text can end with &dropshadow. */
//-------------------------------------------------------------------------------------------------
static UnicodeString lookUpText( const char *string, Bool *dropShadow )
{
	static const char *const DROP_SHADOW = "&dropShadow";

	AsciiString name( string );
	*dropShadow = name.endsWithNoCase( DROP_SHADOW );
	if( *dropShadow )
	{
		for( size_t i = 0; i < strlen( DROP_SHADOW ); ++i )
			name.removeLastChar();
	}

	UnicodeString text;
	if( name.str()[ 0 ] != '$' )
	{
		text.translate( name );
		return text;
	}

	AsciiString label;
	label.format( "APT:%s", name.str() + 1 );
	if( !TheAptPlayer->findString( label, &text ) && !TheAptPlayer->findString( name.str() + 1, &text ) )
		text.translate( label );
	return text;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
static AptAssetString AllocateString( AptAllocateStringParameters *parameters )
{
	AptText *text = new AptText;
	text->m_font = parameters->szFontName ? parameters->szFontName : "Arial";
	text->m_bold = (parameters->nFontStyle & AptFontStyle_Bold) != 0;
	text->m_fontHeight = parameters->fFontHeight;
	text->m_color = parameters->nColour;
	text->m_alignment = parameters->eAlignment;
	// As in the original, the texts of fields with several lines are wrapped, even without bWordWrap:
	// those of the message boxes do not have it. bWordWrap only decides where the text starts.
	text->m_wordWrap = parameters->bMultiline != 0;
	text->m_centerVertically = !(parameters->bMultiline && parameters->bWordWrap);
	text->m_x0 = parameters->x0;
	text->m_y0 = parameters->y0;
	text->m_x1 = parameters->x1;
	text->m_y1 = parameters->y1;

	UnicodeString unicode = lookUpText( parameters->szString ? parameters->szString : "", &text->m_dropShadow );

	Int width = 0, height = 0;
	if( TheDisplayStringManager )
	{
		text->m_displayString = TheDisplayStringManager->newDisplayString();
		if( setTextFont( text, text->m_fontHeight * s_scaleY ) )
		{
			if( text->m_wordWrap )
				text->m_displayString->setWordWrap( (Int)((text->m_x1 - text->m_x0) * s_scaleX + 0.5f) );
			text->m_displayString->setText( unicode );
			text->m_displayString->getSize( &width, &height );
		}
	}

	parameters->fTextWidth = width / s_scaleX;
	parameters->fTextHeight = height / s_scaleY;
	parameters->fStrLen = parameters->fTextWidth;
	parameters->nMaxScroll = 1;
	if( parameters->eBoxAlignment != AptStringAlignment_None )
	{
		// The field gets the size of the text.
		parameters->x1 = text->m_x1 = text->m_x0 + parameters->fTextWidth + 2.0f * TEXT_BORDER;
		parameters->y1 = text->m_y1 = text->m_y0 + parameters->fTextHeight + 2.0f * TEXT_BORDER;
	}
	return text;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
static void DeAllocateString( AptAssetString string, unsigned int ) { delete (AptText *)string; }

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
static void drawString( AptAssetString string, AptMaskRenderOperation maskOperation, int maskDepth )
{
	// @todo texts as masks
	if( maskOperation != AptMaskRenderOperation_None )
		return;

	s_renderer->setMask( maskOperation, maskDepth );
	s_renderer->flush();	// the text draws itself, and it is in front of what came before
	DisplayStringRender( (AptText *)string );
}

/// The movies have no sounds, they ask the game to play them (see the command PlaySound).
static AptAssetSound loadSound( AptAnimationUserData, int, const char * ) { return NULL; }
static void freeSound( AptAssetSound ) { }
static void startSound( AptAssetSound, const char * ) { }
static void startSoundStream( AptAnimationUserData, int ) { }

/// Textures and shapes belong to the movie, which deletes them (see w3dFreeAnimation).
static AptAssetTexture loadTexture( AptAnimationUserData userData, int id ) { return ((W3DAptAnimation *)userData)->loadTexture( id ); }
static void freeTexture( AptAssetTexture ) { }
static void bindTexture( AptAnimationUserData userData, int id, AptAssetTexture texture ) { ((W3DAptAnimation *)userData)->bindTexture( id, (AptTexture *)texture ); }
static AptAssetRenderingUnit loadRenderingUnit( AptAnimationUserData userData, int id ) { return ((W3DAptAnimation *)userData)->loadShapes( id ); }
static void freeRenderingUnit( AptAssetRenderingUnit ) { }

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
static void setVertexMatrix( const AptMatrix *matrix )
{
	AptMatrix scale = { s_scaleX, 0.0f, 0.0f, s_scaleY, 0.0f, 0.0f };
	aptMatrixMul( m_matrixScaled, *matrix, scale );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
static void setColourTransform( const AptCXForm *transform ) { s_colorTransform = *transform; }

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
static void drawRenderingUnit( AptAssetRenderingUnit shapes, AptMaskRenderOperation maskOperation, int maskDepth )
{
	AptShapeContainerRender( *(AptShapeContainer *)shapes, maskOperation, maskDepth );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
static void CustomControlRender( const char *type, const char *target, AptAssetRenderingUnit shapes,
																 const char *properties, AptMaskRenderOperation maskOperation, int maskDepth )
{
	if( maskOperation != AptMaskRenderOperation_None || shapes == NULL )
		return;

	s_renderer->setMask( maskOperation, maskDepth );
	s_renderer->flush();	// the game draws, and that is in front of what came before
	TheAptPlayer->OnCustomRender( type, target, properties, getRenderRegion( *(AptShapeContainer *)shapes ) );
}

//-------------------------------------------------------------------------------------------------
/** As in the original: what the library finds itself is enough */
//-------------------------------------------------------------------------------------------------
static int pointHitTest( float, float, AptAssetMoiveClip ) { return 1; }

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
static void getRealTimeClock( AptSysClock *clock, bool local )
{
	time_t now = time( NULL );
	const struct tm *date = local ? localtime( &now ) : gmtime( &now );
	memset( clock, 0, sizeof( *clock ) );
	if( date == NULL )
		return;
	clock->Second = date->tm_sec;
	clock->Minute = date->tm_min;
	clock->Hour = date->tm_hour;
	clock->Day = date->tm_wday;
	clock->Date = date->tm_mday;
	clock->Month = date->tm_mon + 1;
	clock->Year = date->tm_year + 1900;
}

/// Movies are loaded completely before they start.
static int getBytes( const char *, AptGetBytesEnum ) { return 1; }

static float getStageHeight( void ) { return (float)AptPlayer::STAGE_HEIGHT; }
static float getStageWidth( void ) { return (float)AptPlayer::STAGE_WIDTH; }

///////////////////////////////////////////////////////////////////////////////////////////////////
// PUBLIC FUNCTIONS ///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
W3DAptAux::W3DAptAux( void )
{
	DEBUG_ASSERTCRASH( s_renderer == NULL, ("Should only be one!\n") );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
W3DAptAux::~W3DAptAux( void )
{
	shutdown();
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void W3DAptAux::init( void )
{
	if( s_renderer == NULL )
		s_renderer = new W3DAptRenderer;

	gAptFuncs = AptUserFunctions();
	gAptFuncs.pfnMemAlloc = memAlloc;
	gAptFuncs.pfnMemFree = memFree;
	gAptFuncs.pfnAssertFail = assertFail;
	gAptFuncs.pfnSetBackgroundColour = setBackgroundColour;
	gAptFuncs.pfnDebugPrint = debugPrint;
	gAptFuncs.pfnDebugAddSavedInput = debugAddSavedInput;
	gAptFuncs.pfnDebugSetScreenGrabPending = debugSetScreenGrabPending;
	gAptFuncs.pfnLoadAnimation = w3dLoadAnimation;
	gAptFuncs.pfnFreeAnimation = w3dFreeAnimation;
	gAptFuncs.pfnFreeConstantTable = freeConstantTable;
	gAptFuncs.pfnCommand = command;
	gAptFuncs.pfnLoadVariables = loadVariables;
	gAptFuncs.pfnSetExternVariable = setExternVariable;
	gAptFuncs.pfnGetExternVariable = getExternVariable;
	gAptFuncs.pfnSendVariables = sendVariables;
	gAptFuncs.pfnAllocateString = AllocateString;
	gAptFuncs.pfnDeallocateString = DeAllocateString;
	gAptFuncs.pfnDrawString = drawString;
	gAptFuncs.pfnLoadSound = loadSound;
	gAptFuncs.pfnFreeSound = freeSound;
	gAptFuncs.pfnStartSound = startSound;
	gAptFuncs.pfnStartSoundStream = startSoundStream;
	gAptFuncs.pfnLoadTexture = loadTexture;
	gAptFuncs.pfnFreeTexture = freeTexture;
	gAptFuncs.pfnBindTexture = bindTexture;
	gAptFuncs.pfnLoadRenderingUnit = loadRenderingUnit;
	gAptFuncs.pfnFreeRenderingUnit = freeRenderingUnit;
	gAptFuncs.pfnSetVertexMatrix = setVertexMatrix;
	gAptFuncs.pfnSetColourTransform = setColourTransform;
	gAptFuncs.pfnDrawRenderingUnit = drawRenderingUnit;
	gAptFuncs.pfnCustomControlRender = CustomControlRender;
	gAptFuncs.pfnPointHitTest = pointHitTest;
	gAptFuncs.pfnGetRealTimeClock = getRealTimeClock;
	gAptFuncs.pfnGetBytesTotal = getBytes;
	gAptFuncs.pfnGetBytesLoaded = getBytes;
	gAptFuncs.pfnGetStageHeight = getStageHeight;
	gAptFuncs.pfnGetStageWidth = getStageWidth;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void W3DAptAux::shutdown( void )
{
	delete s_renderer;
	s_renderer = NULL;
}

//-------------------------------------------------------------------------------------------------
/** The movies fill the display, also if it is wider than they are */
//-------------------------------------------------------------------------------------------------
void W3DAptAux::preDraw( void )
{
	int width, height, bits;
	bool windowed;
	WW3D::Get_Device_Resolution( width, height, bits, windowed );
	s_scaleX = (Real)width / AptPlayer::STAGE_WIDTH;
	s_scaleY = (Real)height / AptPlayer::STAGE_HEIGHT;
	s_renderer->begin( width, height );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void W3DAptAux::postDraw( void )
{
	s_renderer->end();
}
