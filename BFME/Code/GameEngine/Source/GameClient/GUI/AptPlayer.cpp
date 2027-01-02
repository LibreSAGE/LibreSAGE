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

// FILE: AptPlayer.cpp ////////////////////////////////////////////////////////////////////////////
// Desc:   Plays the movies of the user interface, and connects them with the game
//
// Derived from the assertions and the log of worldbuilder.exe, and from what the movies of the game
// call. See AptPlayer.h for the names that are guessed.
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine

#include <Apt/Apt.h>

#include "Common/AudioEventRTS.h"
#include "Common/GameAudio.h"
#include "GameClient/GameText.h"
#include "GameClient/Mouse.h"
#include "GameClient/GUI/AptPlayer.h"

///////////////////////////////////////////////////////////////////////////////////////////////////
// PUBLIC DATA ////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

AptPlayer *TheAptPlayer = NULL;

///////////////////////////////////////////////////////////////////////////////////////////////////
// PRIVATE DATA ///////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

/// After a pause, as when a map was loaded, the movies go on where they were (guessed).
static const UnsignedInt MAX_UPDATE_TIME = 500;

/// The library writes names and results without a limit.
static const Int MAX_RESULT_LENGTH = 4096;

static const char *const LEVEL0_MOVIE = "AptLevel0.apt";
static const char *const BACKGROUND_MOVIE = "Background.apt";

///////////////////////////////////////////////////////////////////////////////////////////////////
// PRIVATE FUNCTIONS //////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

//-------------------------------------------------------------------------------------------------
/** The library wants the name without the extension */
//-------------------------------------------------------------------------------------------------
static AsciiString getBaseName( AsciiString name )
{
	if( name.endsWithNoCase( ".apt" ) )
	{
		for( Int i = 0; i < 4; ++i )
			name.removeLastChar();
	}
	return name;
}

//-------------------------------------------------------------------------------------------------
/** @todo belongs to AptUtils.cpp, with the other commands and externs that all movies use: SetBackground,
	* RenderImage, TimerOverlay, OnClickThroughPress, ... */
//-------------------------------------------------------------------------------------------------
static void playSoundCommand( const AsciiString& params )
{
	if( TheAudio == NULL || params.isEmpty() )
		return;

	AudioEventRTS event( params );
	TheAudio->addAudioEvent( &event );
}

//-------------------------------------------------------------------------------------------------
/** Tells a movie that it runs in the game, and not in the program that it was made with. Without it, the
	* movies show what is for testing, and use own variables in place of the externs. So it is always 1.
	* @todo belongs to AptUtils.cpp, too */
//-------------------------------------------------------------------------------------------------
static void inGameExtern( Int callbackID, AsciiString *value, Bool lvalue )
{
	DEBUG_ASSERTCRASH( !lvalue, ("Cannot be an lvalue\n") );
	if( !lvalue )
		*value = "1";
}

///////////////////////////////////////////////////////////////////////////////////////////////////
// PUBLIC FUNCTIONS ///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
AptPlayer::AptPlayer( AptAuxInterface *aux ) :
	m_aux( aux ),
	m_initialized( FALSE ),
	m_drawing( FALSE ),
	m_lastUpdate( 0 ),
	m_commandDepth( 0 ),
	m_background( BACKGROUND_NONE ),
	m_shownBackground( BACKGROUND_NONE ),
	m_hideBackgroundNow( FALSE )
{
	DEBUG_ASSERTCRASH( TheAptPlayer == NULL, ("TheAptPlayer already assigned!\n") );
	TheAptPlayer = this;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
AptPlayer::~AptPlayer( void )
{
	if( m_initialized )
	{
		AptShutdown();
		AptAllocatorShutdown();
		m_aux->shutdown();
	}
	delete m_aux;

	if( TheAptPlayer == this )
		TheAptPlayer = NULL;
}

//-------------------------------------------------------------------------------------------------
/** Starts the library with the movie of level 0, which has to be there for the others */
//-------------------------------------------------------------------------------------------------
void AptPlayer::init( void )
{
	if( m_initialized )
		return;

	m_aux->init();

	AptInitParmsT parameters;
	// The defaults are too small for some movies of the game.
	parameters.iMaxNewMovieClipsPerFrame = 1024;
	parameters.iActionPoolSize = 1024;
	AptAllocatorInitialize();
	AptInitialize( &parameters );
	m_initialized = TRUE;
	m_lastUpdate = timeGetTime();

	AddCommand( "PlaySound", playSoundCommand );
	AddExternHandler( "InGame", inGameExtern );

	AddLevel( LEVEL0_MOVIE );
}

//-------------------------------------------------------------------------------------------------
/** The screens remove their levels themselves */
//-------------------------------------------------------------------------------------------------
void AptPlayer::reset( void )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void AptPlayer::update( void )
{
	UnsignedInt now = timeGetTime();
	UnsignedInt milliseconds = now - m_lastUpdate;
	m_lastUpdate = now;
	updateMovies( min( milliseconds, MAX_UPDATE_TIME ) );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void AptPlayer::updateMovies( UnsignedInt milliseconds )
{
	if( !m_initialized )
		return;

	for( Int level = 0; level < MAX_LEVELS; ++level )
	{
		if( m_levelToAnimData[ level ].m_load )
			LoadLevel( level );
	}

	AptUpdate( milliseconds );

	updateBackground();
	updateFocus();
	updateTooltip();
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void AptPlayer::draw( void )
{
	if( !m_initialized )
		return;

	m_drawing = TRUE;
	m_aux->preDraw();
	AptRender( 0 );
	m_aux->postDraw();
	m_drawing = FALSE;
}

//-------------------------------------------------------------------------------------------------
/** Takes the lowest free level, so that it is above those that are there (except where one of them was
	* removed) */
//-------------------------------------------------------------------------------------------------
Int AptPlayer::AddLevel( const AsciiString& name )
{
	DEBUG_ASSERTCRASH( GetLevelIndex( name ) == NO_LEVEL, ("%s - Level already loaded\n", name.str()) );

	Int level = NO_LEVEL;
	for( Int i = 0; i < MAX_LEVELS && level == NO_LEVEL; ++i )
	{
		if( m_levelToAnimData[ i ].m_level == NO_LEVEL )
			level = i;
	}
	DEBUG_ASSERTCRASH( level != NO_LEVEL, ("To many Levels loaded, unable to load %s\n", name.str()) );
	if( level == NO_LEVEL )
		return NO_LEVEL;

	AnimData& animData = m_levelToAnimData[ level ];
	DEBUG_ASSERTCRASH( !animData.m_loaded, ("m_loaded logic needs to be checked.\n") );
	DEBUG_ASSERTCRASH( !animData.m_load, ("m_load logic needs to be checked.\n") );
	DEBUG_ASSERTCRASH( !animData.m_hasFocus, ("m_hasFocus logic needs to be checked.\n") );
	animData.m_name = name;
	animData.m_level = level;
	animData.m_load = TRUE;

	DEBUG_LOG(( "AptPlayer::AddLevel(%s) -> Level:%d\n", name.str(), level ));
	return level;
}

//-------------------------------------------------------------------------------------------------
/** The library empties the level in its next update, so a movie can do this to itself */
//-------------------------------------------------------------------------------------------------
void AptPlayer::RemoveLevel( Int level )
{
	DEBUG_ASSERTCRASH( level >= 0 && level < MAX_LEVELS, ("Invalid level number:%d\n", level) );
	if( level < 0 || level >= MAX_LEVELS )
		return;

	AnimData& animData = m_levelToAnimData[ level ];
	DEBUG_ASSERTCRASH( animData.m_level != NO_LEVEL, ("This record is not is use, how did you get level number?\n") );
	if( animData.m_level == NO_LEVEL )
		return;

	DEBUG_LOG(( "AptPlayer::RemoveLevel(%d) -> Name:%s\n", level, animData.m_name.str() ));
	if( animData.m_loaded )
		UnloadLevel( level );
	animData = AnimData();

	for( std::vector<Int>::iterator it = m_focusLevel.begin(); it != m_focusLevel.end(); )
	{
		if( *it == level )
			it = m_focusLevel.erase( it );
		else
			++it;
	}
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void AptPlayer::LoadLevel( Int level )
{
	AnimData& animData = m_levelToAnimData[ level ];
	DEBUG_ASSERTCRASH( animData.m_load, ("Level not set to be loaded.\n") );
	DEBUG_ASSERTCRASH( !animData.m_loaded, ("Level already loaded.\n") );

	AsciiString target;
	target.format( "_level%d", level );
	DEBUG_LOG(( "AptPlayer::LoadLevel(%s) -> Level:%d\n", animData.m_name.str(), level ));
	AptLoadAnimation( getBaseName( animData.m_name ).str(), target.str() );
	animData.m_load = FALSE;
	animData.m_loaded = TRUE;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void AptPlayer::UnloadLevel( Int level )
{
	AnimData& animData = m_levelToAnimData[ level ];
	DEBUG_ASSERTCRASH( animData.m_loaded, ("Level is not loaded\n") );

	AsciiString target;
	target.format( "_level%d", level );
	DEBUG_LOG(( "AptPlayer::UnloadLevel(%d) -> Name:%s\n", level, animData.m_name.str() ));
	AptLoadAnimation( "", target.str() );
	animData.m_loaded = FALSE;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
Int AptPlayer::GetLevelIndex( const AsciiString& name ) const
{
	for( Int level = 0; level < MAX_LEVELS; ++level )
	{
		if( m_levelToAnimData[ level ].m_level != NO_LEVEL && m_levelToAnimData[ level ].m_name.compareNoCase( name ) == 0 )
			return level;
	}
	return NO_LEVEL;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
Bool AptPlayer::isLevelLoaded( Int level ) const
{
	return level >= 0 && level < MAX_LEVELS && m_levelToAnimData[ level ].m_loaded && AptDebugGetCurrentFrame( level ) >= 0;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void AptPlayer::SetFocus( Int level )
{
	DEBUG_ASSERTCRASH( level >= 0 && level < MAX_LEVELS, ("Invalid level : %d\n", level) );
	if( level < 0 || level >= MAX_LEVELS || getFocusLevel() == level )
		return;

	m_focusLevel.push_back( level );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
Int AptPlayer::getFocusLevel( void ) const
{
	return m_focusLevel.empty() ? NO_LEVEL : m_focusLevel.back();
}

//-------------------------------------------------------------------------------------------------
/** Not in SetFocus(), because the script of a new level has not run there */
//-------------------------------------------------------------------------------------------------
void AptPlayer::updateFocus( void )
{
	for( Int level = 0; level < MAX_LEVELS; ++level )
	{
		Bool hasFocus = level == getFocusLevel();
		if( m_levelToAnimData[ level ].m_hasFocus == hasFocus || !isLevelLoaded( level ) )
			continue;

		m_levelToAnimData[ level ].m_hasFocus = hasFocus;
		CallFunction( level, "OnFocus", std::vector<AsciiString>( 1, hasFocus ? "1" : "0" ) );
	}
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
AsciiString AptPlayer::CallFunction( Int level, const char *function, const std::vector<AsciiString>& params )
{
	DEBUG_ASSERTCRASH( level >= 0 && level < MAX_LEVELS, ("Invalid level:%d\n", level) );
	if( !m_initialized || level < 0 || level >= MAX_LEVELS || !m_levelToAnimData[ level ].m_loaded )
		return AsciiString::TheEmptyString;

	DEBUG_ASSERTLOG( m_commandDepth == 0, ("****************Warning: Calling an action script function (%s) from code from action script\n", function) );

	AsciiString object;
	object.format( "/_level%d", level );

	// The library takes a list of arguments, which cannot be made at run time.
	enum { MAX_PARAMS = 4 };
	const char *p[ MAX_PARAMS ] = { "", "", "", "" };
	DEBUG_ASSERTCRASH( params.size() <= MAX_PARAMS, ("Too many parameters for %s\n", function) );
	Int count = min( (Int)params.size(), (Int)MAX_PARAMS );
	for( Int i = 0; i < count; ++i )
		p[ i ] = params[ i ].str();

	char result[ MAX_RESULT_LENGTH ] = "";
	AptCallFunction( function, result, object.str(), count, p[ 0 ], p[ 1 ], p[ 2 ], p[ 3 ] );
	DEBUG_LOG(( "AptPlayer::CallFunction: %s %s returned: '%s'\n", object.str(), function, result ));
	return result;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void AptPlayer::ShowBackground( Bool inGame )
{
	if( GetLevelIndex( BACKGROUND_MOVIE ) == NO_LEVEL )
		AddLevel( BACKGROUND_MOVIE );
	m_background = inGame ? BACKGROUND_IN_GAME : BACKGROUND_FRONT_END;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void AptPlayer::HideBackground( Bool now )
{
	m_background = BACKGROUND_NONE;
	m_hideBackgroundNow = now;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void AptPlayer::updateBackground( void )
{
	Int level = GetLevelIndex( BACKGROUND_MOVIE );
	if( m_background == m_shownBackground || !isLevelLoaded( level ) )
		return;

	if( m_background == BACKGROUND_NONE )
	{
		const char *function = m_shownBackground == BACKGROUND_IN_GAME ? "HideInGameBackground" : "HideFrontEndBackground";
		CallFunction( level, function, std::vector<AsciiString>( 1, m_hideBackgroundNow ? "1" : "0" ) );
	}
	else
	{
		CallFunction( level, m_background == BACKGROUND_IN_GAME ? "ShowInGameBackground" : "ShowFrontEndBackground" );
	}
	m_shownBackground = m_background;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void AptPlayer::updateTooltip( void )
{
	if( m_overButtonFuncMap.empty() || TheMouse == NULL || !AptIsMouseOverButton() )
		return;

	char name[ MAX_RESULT_LENGTH ] = "";
	AptGetMouseOverSpriteName( name );
	OverButtonFuncMap::const_iterator buttonFuncIt = m_overButtonFuncMap.find( name );
	if( buttonFuncIt == m_overButtonFuncMap.end() )
		return;

	OverButtonFunc func = buttonFuncIt->second;
	UnicodeString tooltip;
	func( name, &tooltip );
	if( !tooltip.isEmpty() )
		TheMouse->setCursorTooltip( tooltip );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void AptPlayer::AddCommand( const AsciiString& command, const CommandFunc& func )
{
	CommandFunc& oldFunc = m_commandMap[ command ];
	DEBUG_ASSERTCRASH( !oldFunc, ("Command added to different function:%s\n", command.str()) );
	oldFunc = func;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void AptPlayer::RemoveCommand( const AsciiString& command )
{
	DEBUG_ASSERTCRASH( m_commandMap.find( command ) != m_commandMap.end(), ("Does not exist:%s\n", command.str()) );
	m_commandMap.erase( command );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void AptPlayer::AddExternHandler( const AsciiString& externName, const ExternFunc& func, Int callbackID )
{
	ExternHandler& handler = m_externMap[ externName ];
	DEBUG_ASSERTCRASH( !handler.m_func, ("Extern added to different function:%s\n", externName.str()) );
	handler.m_func = func;
	handler.m_callbackID = callbackID;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void AptPlayer::RemoveExternHandler( const AsciiString& externName )
{
	DEBUG_ASSERTCRASH( m_externMap.find( externName ) != m_externMap.end(), ("Does not exist:%s\n", externName.str()) );
	m_externMap.erase( externName );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void AptPlayer::AddOverButtonHandler( const AsciiString& buttonName, const OverButtonFunc& func )
{
	OverButtonFunc& curFunc = m_overButtonFuncMap[ buttonName ];
	DEBUG_ASSERTCRASH( !curFunc, ("Button mapped to different function:%s\n", buttonName.str()) );
	curFunc = func;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void AptPlayer::RemoveOverButtonHandler( const AsciiString& buttonName )
{
	DEBUG_ASSERTCRASH( m_overButtonFuncMap.find( buttonName ) != m_overButtonFuncMap.end(), ("Does not exist:%s\n", buttonName.str()) );
	m_overButtonFuncMap.erase( buttonName );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void AptPlayer::AddCustomRender( const AsciiString& renderType, const CustomRenderFunc& func )
{
	CustomRenderFunc& oldFunc = m_customRenderMap[ renderType ];
	DEBUG_ASSERTCRASH( !oldFunc, ("Command added to different function:%s\n", renderType.str()) );
	oldFunc = func;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void AptPlayer::RemoveCustomRender( const AsciiString& renderType )
{
	DEBUG_ASSERTCRASH( m_customRenderMap.find( renderType ) != m_customRenderMap.end(), ("Does not exist:%s\n", renderType.str()) );
	m_customRenderMap.erase( renderType );
}

//-------------------------------------------------------------------------------------------------
/** The function is copied, because the command may close the screen and so remove it */
//-------------------------------------------------------------------------------------------------
void AptPlayer::OnCommand( const char *command, const char *params )
{
	DEBUG_ASSERTCRASH( command != NULL, ("Apt error\n") );
	if( command == NULL )
		return;
	if( params == NULL )
		params = "";

	DEBUG_LOG(( "AptPlayer::OnCommand(%s, %s)\n", command, params ));
	CommandMap::const_iterator find = m_commandMap.find( command );
	if( find == m_commandMap.end() )
	{
		// The movies have commands that the original does not know either.
		DEBUG_LOG(( "AptPlayer::OnCommand - Command not found:%s\n", command ));
		return;
	}

	CommandFunc func = find->second;
	++m_commandDepth;
	func( params );
	--m_commandDepth;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void AptPlayer::OnCustomRender( const char *renderName, const char *targetName, const char *properties, const IRegion2D& region )
{
	DEBUG_ASSERTCRASH( renderName != NULL, ("Apt Error\n") );
	if( renderName == NULL )
		return;

	CustomRenderMap::const_iterator find = m_customRenderMap.find( renderName );
	if( find == m_customRenderMap.end() )
	{
		DEBUG_LOG(( "AptPlayer::OnCustomRender - Renderer not found:%s\n", renderName ));
		return;
	}

	CustomRenderFunc func = find->second;
	func( targetName ? targetName : "", properties ? properties : "", region );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void AptPlayer::SetExtern( const char *externName, const char *value )
{
	DEBUG_LOG(( "AptPlayer::SetExtern(%s <= %s)\n", externName, value ));
	ExternMap::const_iterator find = m_externMap.find( externName );
	DEBUG_ASSERTCRASH( find != m_externMap.end(), ("extern not found:%s\n", externName) );
	if( find == m_externMap.end() )
		return;

	ExternHandler handler = find->second;
	AsciiString text( value );
	handler.m_func( handler.m_callbackID, &text, TRUE );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
AsciiString AptPlayer::GetExtern( const char *externName )
{
	AsciiString value;
	ExternMap::const_iterator find = m_externMap.find( externName );
	DEBUG_ASSERTCRASH( find != m_externMap.end(), ("extern not found:%s\n", externName) );
	if( find == m_externMap.end() )
		return value;

	ExternHandler handler = find->second;
	handler.m_func( handler.m_callbackID, &value, FALSE );
	DEBUG_LOG(( "AptPlayer::GetExtern(%s -> %s)\n", externName, value.str() ));
	return value;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void AptPlayer::defineString( const AsciiString& label, const UnicodeString& text )
{
	m_stringMap[ label ] = text;
	refreshStrings();
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void AptPlayer::removeString( const AsciiString& label )
{
	m_stringMap.erase( label );
	refreshStrings();
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void AptPlayer::setString( const AsciiString& label, const UnicodeString& text )
{
	StringMap::iterator find = m_stringMap.find( label );
	if( find == m_stringMap.end() )
	{
		DEBUG_LOG(( "AptSetString('%s') DOES NOT YET EXIST\n", label.str() ));
		return;
	}

	if( find->second.compare( text ) != 0 )
	{
		find->second = text;
		refreshStrings();
	}
}

//-------------------------------------------------------------------------------------------------
/** The device looks the texts up when the library makes its text fields, so it has to do this again */
//-------------------------------------------------------------------------------------------------
void AptPlayer::refreshStrings( void )
{
	DEBUG_ASSERTCRASH( !m_drawing, ("The texts cannot change while they are drawn\n") );
	if( m_initialized )
		AptDeallocateAllStrings();
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
Bool AptPlayer::findString( const AsciiString& label, UnicodeString *text ) const
{
	StringMap::const_iterator find = m_stringMap.find( label );
	if( find != m_stringMap.end() )
	{
		*text = find->second;
		return TRUE;
	}

	if( TheGameText == NULL )
		return FALSE;

	Bool exists = FALSE;
	UnicodeString found = TheGameText->fetch( label, &exists );
	if( exists )
		*text = found;
	return exists;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void AptDefineString( const char *label, const UnicodeString& text )
{
	DEBUG_LOG(( "AptDefineString('%s')\n", label ));
	if( TheAptPlayer )
		TheAptPlayer->defineString( label, text );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void AptRemoveString( const char *label )
{
	DEBUG_LOG(( "AptRemoveString('%s')\n", label ));
	if( TheAptPlayer )
		TheAptPlayer->removeString( label );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void AptSetString( const char *label, const UnicodeString& text )
{
	if( TheAptPlayer )
		TheAptPlayer->setString( label, text );
}
