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

// FILE: AptPlayer.h //////////////////////////////////////////////////////////////////////////////
// Desc:   Plays the movies of the user interface, and connects them with the game
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _APTPLAYER_H_
#define _APTPLAYER_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include <functional>
#include <map>
#include <vector>

#include "Common/AsciiString.h"
#include "Common/SubsystemInterface.h"
#include "Common/UnicodeString.h"
#include "Lib/BaseType.h"

/** What the player needs from the device: the functions that the library calls (gAptFuncs), and what
	* has to happen around the drawing. W3DAptAux is the one of W3D. This interface is new, it keeps the
	* device out of the engine; only the names of preDraw and postDraw are in the original. */
//-------------------------------------------------------------------------------------------------
class AptAuxInterface
{
public:
	virtual ~AptAuxInterface() { }

	virtual void init( void ) = 0;			///< sets gAptFuncs, before the library starts
	virtual void shutdown( void ) = 0;	///< after the library has stopped
	virtual void preDraw( void ) = 0;
	virtual void postDraw( void ) = 0;
};

//-------------------------------------------------------------------------------------------------
/** Each movie has a level, and higher levels are in front of lower ones. A screen (AptQuitMenu, ...)
	* adds its movie and registers what the movie calls:
	*
	*	- commands: fscommand( "AptQuitMenu::ReturnToGame", params )
	*	- externs: variables of the game that the script reads or writes, as extern.InGame
	*	- custom renders: parts of the movie that the game draws
	*	- buttons, for the tooltip while the mouse is over them
	*
	* The names of the class, of the functions that start with a capital letter (except SetFocus,
	* ShowBackground, AddCommand, AddCustomRender and the Remove functions of the maps), and of the members m_commandMap, m_externMap,
	* m_overButtonFuncMap, m_customRenderMap, m_levelToAnimData, m_focusLevel, m_level, m_load, m_loaded
	* and m_hasFocus are those of the original, from its assertions and its log. Everything else is
	* guessed, and so are the parameters.
	*
	* @todo There is no input yet. In the original it comes from AptTranslator.cpp, and each level has a
	* window (AptMovieGameWindow.cpp).
	* @todo Nothing draws the custom controls of the movies yet, such as View3D, which is a model. The
	* background of the menus is one (SFE_MenuBkgrnd).
	* @todo The timers (AddTimer) and the lookup of images are missing. */
//-------------------------------------------------------------------------------------------------
class AptPlayer : public SubsystemInterface
{
public:

	enum
	{
		NO_LEVEL = -1,
		MAX_LEVELS = 12,
		TOP_LEVEL = MAX_LEVELS - 1	///< for AptGuiFX
	};

	/// The size of all movies. The device scales it to that of the display.
	enum
	{
		STAGE_WIDTH = 1024,
		STAGE_HEIGHT = 768
	};

	typedef std::function<void( const AsciiString& params )> CommandFunc;
	/** lvalue: the movie writes the variable, otherwise it asks for the value. The callback ID is that of
		* AddExternHandler(), so that one function can be for many variables. */
	typedef std::function<void( Int callbackID, AsciiString *value, Bool lvalue )> ExternFunc;
	/// Sets the tooltip of the button
	typedef std::function<void( const AsciiString& button, UnicodeString *tooltip )> OverButtonFunc;
	/// The region is in pixels of the display
	typedef std::function<void( const AsciiString& target, const AsciiString& properties, const IRegion2D& region )> CustomRenderFunc;

	AptPlayer( AptAuxInterface *aux );	///< takes the device over
	virtual ~AptPlayer( void );

	virtual void init( void );
	virtual void reset( void );
	virtual void update( void );
	virtual void draw( void );

	void updateMovies( UnsignedInt milliseconds );	///< update() with the time since the last one

	// the levels
	/// "QuitMenu.apt"; starts with the next update. NO_LEVEL: in front of the others, except the top level.
	Int AddLevel( const AsciiString& name, Int level = NO_LEVEL );
	void RemoveLevel( Int level );						///< also allowed in a command of the movie itself
	Int GetLevelIndex( const AsciiString& name ) const;	///< NO_LEVEL if there is no such movie
	Bool isLevelLoaded( Int level ) const;		///< its script has run, so its functions can be called

	/// The level on top gets the focus. Movies with a function OnFocus are told.
	void SetFocus( Int level );
	Int getFocusLevel( void ) const;

	/// Calls a function of the script of the level. Returns what it returned.
	AsciiString CallFunction( Int level, const char *function, const std::vector<AsciiString>& params = std::vector<AsciiString>() );

	/// The background of the menus, or that of the menus in the game
	void ShowBackground( Bool inGame );
	void HideBackground( Bool now = FALSE );	///< now: without the animation

	// what movies can call
	void AddCommand( const AsciiString& command, const CommandFunc& func );
	void RemoveCommand( const AsciiString& command );
	void AddExternHandler( const AsciiString& externName, const ExternFunc& func, Int callbackID = 0 );
	void RemoveExternHandler( const AsciiString& externName );
	void AddOverButtonHandler( const AsciiString& buttonName, const OverButtonFunc& func );
	void RemoveOverButtonHandler( const AsciiString& buttonName );
	void AddCustomRender( const AsciiString& renderType, const CustomRenderFunc& func );
	void RemoveCustomRender( const AsciiString& renderType );

	// from the device
	void OnCommand( const char *command, const char *params );
	void OnCustomRender( const char *renderName, const char *targetName, const char *properties, const IRegion2D& region );
	void SetExtern( const char *externName, const char *value );
	AsciiString GetExtern( const char *externName );

	// the texts that the game sets, see AptDefineString()
	void defineString( const AsciiString& label, const UnicodeString& text );
	void removeString( const AsciiString& label );
	void setString( const AsciiString& label, const UnicodeString& text );
	/// The text for "APT:Pause", or FALSE. Those of the game are also found in TheGameText.
	Bool findString( const AsciiString& label, UnicodeString *text ) const;

private:

	struct AnimData
	{
		AnimData() : m_level( NO_LEVEL ), m_load( FALSE ), m_loaded( FALSE ), m_hasFocus( FALSE ) { }

		AsciiString m_name;
		Int m_level;			///< NO_LEVEL: not in use
		Bool m_load;			///< the movie should be loaded
		Bool m_loaded;		///< the library has been told to load it
		Bool m_hasFocus;	///< the movie knows that it has the focus
	};

	struct ExternHandler
	{
		ExternFunc m_func;
		Int m_callbackID;
	};

	enum BackgroundType
	{
		BACKGROUND_NONE,
		BACKGROUND_FRONT_END,
		BACKGROUND_IN_GAME
	};

	typedef std::map<AsciiString, CommandFunc> CommandMap;
	typedef std::map<AsciiString, ExternHandler> ExternMap;
	typedef std::map<AsciiString, OverButtonFunc> OverButtonFuncMap;
	typedef std::map<AsciiString, CustomRenderFunc> CustomRenderMap;
	typedef std::map<AsciiString, UnicodeString> StringMap;

	void LoadLevel( Int level );
	void UnloadLevel( Int level );
	void updateFocus( void );
	void updateBackground( void );
	void updateTooltip( void );
	void refreshStrings( void );

	AptAuxInterface *m_aux;
	Bool m_initialized;
	Bool m_drawing;
	UnsignedInt m_lastUpdate;
	Int m_commandDepth;		///< how many commands of movies are running

	AnimData m_levelToAnimData[ MAX_LEVELS ];
	std::vector<Int> m_focusLevel;	///< the last one has the focus

	BackgroundType m_background;			///< what should be there
	BackgroundType m_shownBackground;	///< what the movie shows
	Bool m_hideBackgroundNow;

	CommandMap m_commandMap;
	ExternMap m_externMap;
	OverButtonFuncMap m_overButtonFuncMap;
	CustomRenderMap m_customRenderMap;
	StringMap m_stringMap;
};

extern AptPlayer *TheAptPlayer;

/** The text fields of the movies have labels such as $Pause, which is the text APT:Pause. Most are in
	* the file of the texts. These add others, or change them while the movie runs. */
void AptDefineString( const char *label, const UnicodeString& text );
void AptRemoveString( const char *label );
void AptSetString( const char *label, const UnicodeString& text );

#endif // _APTPLAYER_H_
