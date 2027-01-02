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

// FILE: AptUtils.cpp /////////////////////////////////////////////////////////////////////////////
// Desc:   What all movies of the user interface can call
//
// The names and what they do are from worldbuilder.exe. The names of the functions are guessed.
//
// @todo The original has more here: the commands CloseWindow, OnClickThroughPress and
// OnClickThroughRelease, the custom renders RenderImage, RenderImageDisabled and TimerOverlay, and
// functions for the paths in movies and for the images of ranks (AptRankIcon).
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine

#include "Common/AudioEventRTS.h"
#include "Common/GameAudio.h"
#include "GameClient/Mouse.h"
#include "GameClient/GUI/AptPlayer.h"
#include "GameClient/GUI/AptUtils.h"

///////////////////////////////////////////////////////////////////////////////////////////////////
// PRIVATE FUNCTIONS //////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
static void mouseSetVisibility( const AsciiString& params )
{
	if( TheMouse )
		TheMouse->setVisibility( params.compare( "true" ) == 0 );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
static void playSound( const AsciiString& params )
{
	if( TheAudio == NULL || params.isEmpty() )
		return;

	AudioEventRTS event( params );
	TheAudio->addAudioEvent( &event );
}

//-------------------------------------------------------------------------------------------------
/** The background is always that of the menus outside of the game */
//-------------------------------------------------------------------------------------------------
static void setBackground( const AsciiString& params )
{
	if( params.compare( "fadein" ) == 0 )
		TheAptPlayer->ShowBackground( FALSE );
	else if( params.compare( "fadeout" ) == 0 )
		TheAptPlayer->HideBackground( FALSE );
	else if( params.compare( "off" ) == 0 )
		TheAptPlayer->HideBackground( TRUE );
}

//-------------------------------------------------------------------------------------------------
/** Tells a movie that it runs in the game, and not in the program that it was made with. Without it, the
	* movies show what is for testing, and use own variables in place of the externs. So it is always 1. */
//-------------------------------------------------------------------------------------------------
static void inGame( Int callbackID, AsciiString *value, Bool lvalue )
{
	DEBUG_ASSERTCRASH( !lvalue, ("Cannot be an lvalue\n") );
	if( !lvalue )
		*value = "1";
}

//-------------------------------------------------------------------------------------------------
/** Whether the movies write what they do to the log. The original has a variable for it. */
//-------------------------------------------------------------------------------------------------
static void doTrace( Int callbackID, AsciiString *value, Bool lvalue )
{
	DEBUG_ASSERTCRASH( !lvalue, ("Cannot be an lvalue\n") );
	if( !lvalue )
	{
#ifdef DEBUG_LOGGING
		*value = "1";
#else
		*value = "0";
#endif
	}
}

///////////////////////////////////////////////////////////////////////////////////////////////////
// PUBLIC FUNCTIONS ///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void AptRegisterUtils( void )
{
	TheAptPlayer->AddCommand( "MouseSetVisibility", mouseSetVisibility );
	TheAptPlayer->AddCommand( "PlaySound", playSound );
	TheAptPlayer->AddCommand( "SetBackground", setBackground );
	TheAptPlayer->AddExternHandler( "InGame", inGame );
	TheAptPlayer->AddExternHandler( "DoTrace", doTrace );
}
