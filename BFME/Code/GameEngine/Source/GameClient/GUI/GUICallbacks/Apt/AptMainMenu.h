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

// FILE: AptMainMenu.h ////////////////////////////////////////////////////////////////////////////
// Desc:   The first menu: campaigns, skirmish, multiplayer, options, credits and exit
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _APTMAINMENU_H_
#define _APTMAINMENU_H_

#include "Common/AsciiString.h"
#include "Common/GameCommon.h"

struct IRegion2D;

//-------------------------------------------------------------------------------------------------
/** The movie MainMenu.apt. Its submenus are in the movie itself. The name s_instance and those of the
	* commands are from the original, the others are guessed.
	*
	* @todo Nothing opens it yet: the shell still has the windows of Zero Hour. In the original it is a
	* layout of the shell (AptWindowLayout.cpp). */
//-------------------------------------------------------------------------------------------------
class AptMainMenu
{
public:
	static void show( void );			///< needs TheAptPlayer
	static void hide( void );
	static void update( void );		///< AptPlayer calls it
	static void escape( void );		///< the key: leaves a submenu, or asks whether to exit
	static Bool isVisible( void ) { return s_instance != NULL; }

private:
	/// The variables of the movie
	enum
	{
		EXTERN_LEVEL,							///< MainMenuLevel: the submenu, empty for the first one
		EXTERN_CONTINUE,					///< MainMenuContinueCampaign: whether there is a game to continue
		EXTERN_BATTLE_SCHOOL = 3	///< BlinkBattleSchoolOff
	};

	AptMainMenu( void );
	~AptMainMenu( void );

	// The commands of the movie
	static void OnInitialized( const AsciiString& params );
	static void GoodCampaign( const AsciiString& params );	///< params: the difficulty
	static void EvilCampaign( const AsciiString& params );
	static void ContinueCampaign( const AsciiString& params );
	static void Credits( const AsciiString& params );
	static void CreditsExit( const AsciiString& params );
	static void ExitGame( const AsciiString& params );
	static void MultiplayerButtonPressed( const AsciiString& params );
	static void BattleSchool( const AsciiString& params );
	static void missingScreen( const AsciiString& params );

	static void RenderCredits( const AsciiString& target, const AsciiString& properties, const IRegion2D& region );
	static void onExtern( Int callbackID, AsciiString *value, Bool lvalue );

	void startCampaign( Bool isGood, const AsciiString& difficulty );

	static AptMainMenu *s_instance;

	Int m_level;
	AsciiString m_menuLevel;
	Bool m_isBattleSchoolSeen;
	Bool m_showMainMenu;
	Bool m_hideCredits;
};

#endif // _APTMAINMENU_H_
