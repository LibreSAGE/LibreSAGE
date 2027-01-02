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

// FILE: AptGuiFX.cpp /////////////////////////////////////////////////////////////////////////////
// Desc:   The movie in front of all others: tooltips, and the end of a game
//
// The movie, its functions, its level and the size of the tooltip are those of the original.
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine

#include "GameClient/Display.h"
#include "GameClient/DisplayString.h"
#include "GameClient/DisplayStringManager.h"
#include "GameClient/GameFont.h"
#include "GameClient/GUI/AptPlayer.h"
#include "GameClient/GUI/GUICallbacks/Apt/AptGuiFX.h"

///////////////////////////////////////////////////////////////////////////////////////////////////
// PRIVATE DATA ///////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

static const char *const MOVIE = "GuiFX.apt";

/// Longer lines are wrapped
static const Int TOOLTIP_MAX_WIDTH = 255;

static DisplayString *tooltipDisplayString = NULL;
static Color tooltipColor = 0;

///////////////////////////////////////////////////////////////////////////////////////////////////
// PRIVATE FUNCTIONS //////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

//-------------------------------------------------------------------------------------------------
/** Pixels of the display for one of the movie */
//-------------------------------------------------------------------------------------------------
static void getScale( Real *x, Real *y )
{
	*x = TheDisplay ? (Real)TheDisplay->getWidth() / AptPlayer::STAGE_WIDTH : 1.0f;
	*y = TheDisplay ? (Real)TheDisplay->getHeight() / AptPlayer::STAGE_HEIGHT : 1.0f;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
static void freeTooltip( void )
{
	if( tooltipDisplayString && TheDisplayStringManager )
		TheDisplayStringManager->freeDisplayString( tooltipDisplayString );
	tooltipDisplayString = NULL;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
static void call( const char *function, const AsciiString& a = AsciiString::TheEmptyString,
									const AsciiString& b = AsciiString::TheEmptyString, const AsciiString& c = AsciiString::TheEmptyString )
{
	std::vector<AsciiString> params;
	params.push_back( a );
	params.push_back( b );
	params.push_back( c );
	TheAptPlayer->CallFunction( AptGuiFX::getLevel(), function, params );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
static AsciiString toString( Real value )
{
	AsciiString text;
	text.format( "%g", value );
	return text;
}

//-------------------------------------------------------------------------------------------------
/** The movie draws the box, and this the text in it. The box still has it while it closes. */
//-------------------------------------------------------------------------------------------------
static void renderToolTipText( const AsciiString& target, const AsciiString& properties, const IRegion2D& region )
{
	if( tooltipDisplayString == NULL )
		return;

	Int width = 0, height = 0;
	tooltipDisplayString->getSize( &width, &height );
	tooltipDisplayString->draw( (region.lo.x + region.hi.x - width) / 2, (region.lo.y + region.hi.y - height) / 2,
		tooltipColor, GameMakeColor( 0, 0, 0, 255 ) );
}

///////////////////////////////////////////////////////////////////////////////////////////////////
// PUBLIC FUNCTIONS ///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void AptGuiFX::init( void )
{
	DEBUG_ASSERTCRASH( TheAptPlayer, ("TheAptPlayer needs to be configured first.\n") );
	if( TheAptPlayer == NULL || TheAptPlayer->GetLevelIndex( MOVIE ) != AptPlayer::NO_LEVEL )
		return;

	TheAptPlayer->AddCustomRender( "ToolTipText", renderToolTipText );
	TheAptPlayer->AddLevel( MOVIE, AptPlayer::TOP_LEVEL );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void AptGuiFX::shutdown( void )
{
	freeTooltip();
	if( TheAptPlayer == NULL || TheAptPlayer->GetLevelIndex( MOVIE ) == AptPlayer::NO_LEVEL )
		return;

	TheAptPlayer->RemoveLevel( AptPlayer::TOP_LEVEL );
	TheAptPlayer->RemoveCustomRender( "ToolTipText" );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
Int AptGuiFX::getLevel( void )
{
	if( TheAptPlayer == NULL )
		return AptPlayer::NO_LEVEL;
	Int level = TheAptPlayer->GetLevelIndex( MOVIE );
	return TheAptPlayer->isLevelLoaded( level ) ? level : (Int)AptPlayer::NO_LEVEL;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void AptGuiFX::ShowToolTip( const UnicodeString& text, const AsciiString& fontName, Int pointSize, Bool bold, Color color )
{
	freeTooltip();
	if( getLevel() == AptPlayer::NO_LEVEL )
		return;

	Real scaleX, scaleY;
	getScale( &scaleX, &scaleY );
	GameFont *font = TheFontLibrary->getFont( fontName, max( (Int)(pointSize * min( scaleX, scaleY )), 1 ), bold );
	DEBUG_ASSERTCRASH( font, ("Unable to create font: %s\n", fontName.str()) );
	if( font == NULL )
		return;

	tooltipColor = color;
	tooltipDisplayString = TheDisplayStringManager->newDisplayString();
	tooltipDisplayString->setFont( font );
	tooltipDisplayString->setWordWrap( TOOLTIP_MAX_WIDTH );
	tooltipDisplayString->setWordWrapCentered( TRUE );
	tooltipDisplayString->setText( text );

	Int width = 0, height = 0;
	tooltipDisplayString->getSize( &width, &height );
	Int border = (font->height + 1) / 3;
	// The box is made of two halves, left and right of its position.
	call( "ShowToolTip", toString( (width + border) / scaleX * 0.5f ), toString( (height + border) / scaleY ) );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void AptGuiFX::HideToolTip( void )
{
	if( tooltipDisplayString == NULL )
		return;

	freeTooltip();
	if( getLevel() != AptPlayer::NO_LEVEL )
		call( "HideToolTip" );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void AptGuiFX::MoveToolTip( Int x, Int y )
{
	if( tooltipDisplayString == NULL || getLevel() == AptPlayer::NO_LEVEL )
		return;

	Real scaleX, scaleY;
	getScale( &scaleX, &scaleY );
	call( "MoveToolTip", toString( x / scaleX ), toString( y / scaleY ) );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void AptGuiFX::ShowEndGame( Bool isGood, const AsciiString& sound1, const AsciiString& sound2 )
{
	if( getLevel() != AptPlayer::NO_LEVEL )
		call( "ShowEndGame", isGood ? "1" : "0", sound1, sound2 );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void AptGuiFX::HideEndGame( void )
{
	if( getLevel() != AptPlayer::NO_LEVEL )
		call( "HideEndGame" );
}
