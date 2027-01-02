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

// FILE: AptMainMenu.cpp //////////////////////////////////////////////////////////////////////////
// Desc:   The first menu: campaigns, skirmish, multiplayer, options, credits and exit
//
// The movie, its commands and variables, the name of the saved game, and how the difficulty is written
// are those of the original.
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine

#include "Common/AudioAffect.h"
#include "Common/AudioEventRTS.h"
#include "Common/GameAudio.h"
#include "Common/GameEngine.h"
#include "Common/GameState.h"
#include "GameClient/Credits.h"
#include "GameClient/GUI/AptPlayer.h"
#include "GameClient/GUI/GUICallbacks/Apt/AptMainMenu.h"
#include "GameLogic/GameLogic.h"
#include "GameLogic/ScriptEngine.h"

///////////////////////////////////////////////////////////////////////////////////////////////////
// PRIVATE DATA ///////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

AptMainMenu *AptMainMenu::s_instance = NULL;

/// The game saves the campaign here itself
static const char *const s_autoSaveFileName = "00000000.sav";

/// The commands of screens that do not exist yet.
/// @todo AptSaveLoad.cpp, AptSkirmish.cpp, AptOptions.cpp, AptLanLobby.cpp, AptOnlineLogin.cpp, and the tutorial
static const char *const s_missingScreens[] =
{
	"AptMainMenu::LoadCampaign",
	"AptMainMenu::LoadGame",
	"AptMainMenu::LoadReplay",
	"AptMainMenu::Skirmish",
	"AptMainMenu::Options",
	"AptMainMenu::LAN",
	"AptMainMenu::OnlineButtonPressed",
	"AptMainMenu::Tutorial",
	"AptMainMenu::LevelSelect"
};

///////////////////////////////////////////////////////////////////////////////////////////////////
// PRIVATE FUNCTIONS //////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

//-------------------------------------------------------------------------------------------------
/** @todo The original also has AcceptFireWallButton and CancelFireWallButton (it asks before it opens the
	* firewall of Windows), TutorialExit and StopGameMovie. */
//-------------------------------------------------------------------------------------------------
AptMainMenu::AptMainMenu( void ) :
	m_level( AptPlayer::NO_LEVEL ),
	m_isBattleSchoolSeen( FALSE ),
	m_showMainMenu( FALSE ),
	m_hideCredits( FALSE )
{
	DEBUG_ASSERTCRASH( s_instance == NULL, ("Should only be one!\n") );
	s_instance = this;

	TheAptPlayer->AddCommand( "AptMainMenu::OnInitialized", OnInitialized );
	TheAptPlayer->AddCommand( "AptMainMenu::GoodCampaign", GoodCampaign );
	TheAptPlayer->AddCommand( "AptMainMenu::EvilCampaign", EvilCampaign );
	TheAptPlayer->AddCommand( "AptMainMenu::ContinueCampaign", ContinueCampaign );
	TheAptPlayer->AddCommand( "AptMainMenu::Credits", Credits );
	TheAptPlayer->AddCommand( "AptMainMenu::CreditsExit", CreditsExit );
	TheAptPlayer->AddCommand( "AptMainMenu::ExitGame", ExitGame );
	TheAptPlayer->AddCommand( "AptMainMenu::MultiplayerButtonPressed", MultiplayerButtonPressed );
	TheAptPlayer->AddCommand( "AptMainMenu::BattleSchool", BattleSchool );
	for( Int i = 0; i < (Int)(sizeof( s_missingScreens ) / sizeof( s_missingScreens[ 0 ] )); ++i )
		TheAptPlayer->AddCommand( s_missingScreens[ i ], missingScreen );

	TheAptPlayer->AddExternHandler( "MainMenuLevel", onExtern, EXTERN_LEVEL );
	TheAptPlayer->AddExternHandler( "MainMenuContinueCampaign", onExtern, EXTERN_CONTINUE );
	TheAptPlayer->AddExternHandler( "BlinkBattleSchoolOff", onExtern, EXTERN_BATTLE_SCHOOL );
	TheAptPlayer->AddCustomRender( "AptMainMenu::RenderCredits", RenderCredits );

	m_level = TheAptPlayer->AddLevel( "MainMenu.apt" );
	TheAptPlayer->SetFocus( m_level );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
AptMainMenu::~AptMainMenu( void )
{
	DEBUG_ASSERTCRASH( this == s_instance, ("Destroyed more than once!\n") );
	if( TheCredits )
		CreditsExit( AsciiString::TheEmptyString );
	s_instance = NULL;

	if( m_level != AptPlayer::NO_LEVEL )
		TheAptPlayer->RemoveLevel( m_level );

	TheAptPlayer->RemoveCommand( "AptMainMenu::OnInitialized" );
	TheAptPlayer->RemoveCommand( "AptMainMenu::GoodCampaign" );
	TheAptPlayer->RemoveCommand( "AptMainMenu::EvilCampaign" );
	TheAptPlayer->RemoveCommand( "AptMainMenu::ContinueCampaign" );
	TheAptPlayer->RemoveCommand( "AptMainMenu::Credits" );
	TheAptPlayer->RemoveCommand( "AptMainMenu::CreditsExit" );
	TheAptPlayer->RemoveCommand( "AptMainMenu::ExitGame" );
	TheAptPlayer->RemoveCommand( "AptMainMenu::MultiplayerButtonPressed" );
	TheAptPlayer->RemoveCommand( "AptMainMenu::BattleSchool" );
	for( Int i = 0; i < (Int)(sizeof( s_missingScreens ) / sizeof( s_missingScreens[ 0 ] )); ++i )
		TheAptPlayer->RemoveCommand( s_missingScreens[ i ] );

	TheAptPlayer->RemoveExternHandler( "MainMenuLevel" );
	TheAptPlayer->RemoveExternHandler( "MainMenuContinueCampaign" );
	TheAptPlayer->RemoveExternHandler( "BlinkBattleSchoolOff" );
	TheAptPlayer->RemoveCustomRender( "AptMainMenu::RenderCredits" );
}

//-------------------------------------------------------------------------------------------------
/** The movie is empty until it is told to show the menu */
//-------------------------------------------------------------------------------------------------
void AptMainMenu::OnInitialized( const AsciiString& params )
{
	if( s_instance == NULL )
		return;

	// Buttons for testing, which the original shows if a setting allows it.
	TheAptPlayer->CallFunction( s_instance->m_level, "ShowDebugButtons", std::vector<AsciiString>( 1, "0" ) );
	s_instance->m_showMainMenu = TRUE;
}

//-------------------------------------------------------------------------------------------------
/** @todo The campaigns are those of the Living World, which does not exist yet. The original sets the
	* campaign and the difficulty, fades out and starts it. */
//-------------------------------------------------------------------------------------------------
void AptMainMenu::startCampaign( Bool isGood, const AsciiString& params )
{
	GameDifficulty difficulty = DIFFICULTY_NORMAL;
	if( params.str()[ 0 ] == 'E' )
		difficulty = DIFFICULTY_EASY;
	else if( params.str()[ 0 ] == 'H' )
		difficulty = DIFFICULTY_HARD;
	if( TheScriptEngine )
		TheScriptEngine->setGlobalDifficulty( difficulty );

	DEBUG_LOG(( "AptMainMenu: cannot start the %s campaign yet\n", isGood ? "good" : "evil" ));
	missingScreen( params );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void AptMainMenu::GoodCampaign( const AsciiString& params )
{
	if( s_instance )
		s_instance->startCampaign( TRUE, params );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void AptMainMenu::EvilCampaign( const AsciiString& params )
{
	if( s_instance )
		s_instance->startCampaign( FALSE, params );
}

//-------------------------------------------------------------------------------------------------
/** Loads it like the menu for saved games of Zero Hour does */
//-------------------------------------------------------------------------------------------------
void AptMainMenu::ContinueCampaign( const AsciiString& params )
{
	Bool exists = TheGameState && TheGameState->doesSaveGameExist( s_autoSaveFileName );
	DEBUG_ASSERTCRASH( exists, ("Button should be disabled\n") );
	if( !exists )
	{
		missingScreen( params );
		return;
	}

	AvailableGameInfo game;
	game.filename = s_autoSaveFileName;
	game.next = NULL;
	game.prev = NULL;
	TheGameState->getSaveGameInfoFromFile( game.filename, &game.saveGameInfo );

	hide();
	TheGameLogic->prepareNewGame( GAME_SINGLE_PLAYER, DIFFICULTY_NORMAL, 0 );
	// @todo tell the player if it fails (AptMessageBox)
	if( TheGameState->loadGame( game ) != SC_OK )
		DEBUG_LOG(( "AptMainMenu: cannot load %s\n", s_autoSaveFileName ));
}

//-------------------------------------------------------------------------------------------------
/** As the menu for the credits of Zero Hour */
//-------------------------------------------------------------------------------------------------
void AptMainMenu::Credits( const AsciiString& params )
{
	delete TheCredits;
	TheCredits = new CreditsManager;
	TheCredits->load();
	TheCredits->init();

	if( TheAudio )
	{
		AudioEventRTS event( AsciiString( "Credits" ) );
		event.setShouldFade( TRUE );
		TheAudio->addAudioEvent( &event );
	}
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void AptMainMenu::CreditsExit( const AsciiString& params )
{
	if( TheCredits )
		TheCredits->reset();
	delete TheCredits;
	TheCredits = NULL;
	if( s_instance )
		s_instance->m_hideCredits = FALSE;

	if( TheAudio )
		TheAudio->stopAudio( AudioAffect_Music );
}

//-------------------------------------------------------------------------------------------------
/** The movie draws the page, and this the text on it */
//-------------------------------------------------------------------------------------------------
void AptMainMenu::RenderCredits( const AsciiString& target, const AsciiString& properties, const IRegion2D& region )
{
	if( TheCredits )
		TheCredits->draw();
}

//-------------------------------------------------------------------------------------------------
/** The movie has asked the player already */
//-------------------------------------------------------------------------------------------------
void AptMainMenu::ExitGame( const AsciiString& params )
{
	hide();
	if( TheAudio )
		TheAudio->stopAudio( AudioAffect_Sound );
	if( TheGameEngine )
		TheGameEngine->setQuitting( TRUE );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void AptMainMenu::MultiplayerButtonPressed( const AsciiString& params )
{
	if( s_instance )
		TheAptPlayer->CallFunction( s_instance->m_level, "StartMultiplayerNav" );
}

//-------------------------------------------------------------------------------------------------
/** The movie shows the videos itself. Its button blinks until this was called.
	* @todo The original remembers it in the settings (FlashTutorial). */
//-------------------------------------------------------------------------------------------------
void AptMainMenu::BattleSchool( const AsciiString& params )
{
	if( s_instance )
		s_instance->m_isBattleSchoolSeen = TRUE;
}

//-------------------------------------------------------------------------------------------------
/** The menu has closed itself for the next screen, so without one it has to come back */
//-------------------------------------------------------------------------------------------------
void AptMainMenu::missingScreen( const AsciiString& params )
{
	if( s_instance == NULL )
		return;

	s_instance->m_menuLevel.clear();
	s_instance->m_showMainMenu = TRUE;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void AptMainMenu::onExtern( Int callbackID, AsciiString *value, Bool lvalue )
{
	if( s_instance == NULL )
		return;

	switch( callbackID )
	{
		case EXTERN_LEVEL:
			if( lvalue )
				s_instance->m_menuLevel = *value;
			else
				*value = s_instance->m_menuLevel;
			break;

		case EXTERN_CONTINUE:
			if( !lvalue )
				*value = TheGameState && TheGameState->doesSaveGameExist( s_autoSaveFileName ) ? "1" : "0";
			break;

		case EXTERN_BATTLE_SCHOOL:
			if( !lvalue )
				*value = s_instance->m_isBattleSchoolSeen ? "1" : "0";
			break;
	}
}

///////////////////////////////////////////////////////////////////////////////////////////////////
// PUBLIC FUNCTIONS ///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void AptMainMenu::show( void )
{
	if( s_instance == NULL && TheAptPlayer )
		new AptMainMenu;	// sets s_instance
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void AptMainMenu::hide( void )
{
	delete s_instance;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void AptMainMenu::update( void )
{
	if( s_instance == NULL || !TheAptPlayer->isLevelLoaded( s_instance->m_level ) )
		return;

	if( s_instance->m_showMainMenu )
	{
		s_instance->m_showMainMenu = FALSE;
		TheAptPlayer->CallFunction( s_instance->m_level, "ShowMainMenu" );
	}

	if( TheCredits && !s_instance->m_hideCredits )
	{
		TheCredits->update();
		if( TheCredits->isFinished() )
		{
			// The movie answers with CreditsExit.
			s_instance->m_hideCredits = TRUE;
			TheAptPlayer->CallFunction( s_instance->m_level, "HideCredits" );
		}
	}
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void AptMainMenu::escape( void )
{
	if( s_instance )
		TheAptPlayer->CallFunction( s_instance->m_level, "EscapeKeyPressed" );
}
