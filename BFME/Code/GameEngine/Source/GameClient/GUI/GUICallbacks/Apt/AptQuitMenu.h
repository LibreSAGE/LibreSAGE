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

// FILE: AptQuitMenu.h ////////////////////////////////////////////////////////////////////////////
// Desc:   The menu during a game: resume, options, save, load, restart and exit
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _APTQUITMENU_H_
#define _APTQUITMENU_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "Common/AsciiString.h"
#include "Lib/BaseType.h"

//-------------------------------------------------------------------------------------------------
/** The movie QuitMenu.apt. It exists as long as the menu is open. The names s_instance and those of the
	* commands (OnInitialized to LoadMenu) are from the original, the others are guessed.
	*
	* @todo Nothing opens it yet: the key for the menu still leads to ToggleQuitMenu() of Zero Hour. */
//-------------------------------------------------------------------------------------------------
class AptQuitMenu
{
public:
	static void show( void );		///< pauses the game, if that is possible. Needs TheAptPlayer.
	static void hide( void );		///< lets the game go on
	static void toggle( void );	///< does not open it while there is no game to pause, as in Zero Hour
	static Bool isVisible( void ) { return s_instance != NULL; }

private:
	AptQuitMenu( void );
	~AptQuitMenu( void );

	// The commands of the movie. It asks the player itself before it restarts or exits. They are static,
	// as most of them delete the instance.
	static void OnInitialized( const AsciiString& params );
	static void RestartMission( const AsciiString& params );
	static void ExitMission( const AsciiString& params );
	static void OptionsScreen( const AsciiString& params );
	static void ReturnToGame( const AsciiString& params );
	static void SaveMenu( const AsciiString& params );
	static void LoadMenu( const AsciiString& params );

	void disableButton( const char *name );

	static AptQuitMenu *s_instance;

	Int m_level;
	Bool m_hasPaused;
};

#endif // _APTQUITMENU_H_
