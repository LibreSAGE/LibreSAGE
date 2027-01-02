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

// FILE: AptQuitMenu.cpp //////////////////////////////////////////////////////////////////////////
// Desc:   The menu during a game: resume, options, save, load, restart and exit
//
// The movie, its commands, the names of the buttons and the text APT:Pause are those of the original.
// What the commands do is based on QuitMenu.cpp of Zero Hour, of which the original has parts, too (the
// log of RestartMission).
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine

#include "Common/GameEngine.h"
#include "Common/GameState.h"
#include "Common/GlobalData.h"
#include "Common/MessageStream.h"
#include "Common/RandomValue.h"
#include "Common/Recorder.h"
#include "GameClient/GameText.h"
#include "GameClient/GUICallbacks.h"
#include "GameClient/InGameUI.h"
#include "GameClient/Mouse.h"
#include "GameClient/GUI/AptPlayer.h"
#include "GameClient/GUI/GUICallbacks/Apt/AptQuitMenu.h"
#include "GameLogic/GameLogic.h"
#include "GameLogic/ScriptEngine.h"
#include "GameNetwork/GameInfo.h"

///////////////////////////////////////////////////////////////////////////////////////////////////
// PRIVATE DATA ///////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

AptQuitMenu *AptQuitMenu::s_instance = NULL;

static const char *const PAUSE_TEXT = "APT:Pause";

///////////////////////////////////////////////////////////////////////////////////////////////////
// PRIVATE FUNCTIONS //////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
AptQuitMenu::AptQuitMenu( void ) :
	m_level( AptPlayer::NO_LEVEL ),
	m_hasPaused( FALSE )
{
	DEBUG_ASSERTCRASH( s_instance == NULL, ("Should only be one!\n") );
	s_instance = this;

	TheAptPlayer->AddCommand( "AptQuitMenu::OnInitialized", OnInitialized );
	TheAptPlayer->AddCommand( "AptQuitMenu::RestartMission", RestartMission );
	TheAptPlayer->AddCommand( "AptQuitMenu::ExitMission", ExitMission );
	TheAptPlayer->AddCommand( "AptQuitMenu::OptionsScreen", OptionsScreen );
	TheAptPlayer->AddCommand( "AptQuitMenu::ReturnToGame", ReturnToGame );
	TheAptPlayer->AddCommand( "AptQuitMenu::SaveMenu", SaveMenu );
	TheAptPlayer->AddCommand( "AptQuitMenu::LoadMenu", LoadMenu );

	// The title. That it is only changed where the game goes on is guessed.
	if( TheGameLogic->isInMultiplayerGame() )
	{
		AptDefineString( PAUSE_TEXT, TheGameText->fetch( "GUI:Menu" ) );
	}
	else
	{
		TheGameLogic->setGamePaused( TRUE );
		m_hasPaused = TRUE;
	}

	m_level = TheAptPlayer->AddLevel( "QuitMenu.apt" );
	TheAptPlayer->SetFocus( m_level );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
AptQuitMenu::~AptQuitMenu( void )
{
	DEBUG_ASSERTCRASH( this == s_instance, ("Destroyed more than once!\n") );
	s_instance = NULL;

	if( m_level != AptPlayer::NO_LEVEL )
		TheAptPlayer->RemoveLevel( m_level );
	TheAptPlayer->RemoveCommand( "AptQuitMenu::OnInitialized" );
	TheAptPlayer->RemoveCommand( "AptQuitMenu::RestartMission" );
	TheAptPlayer->RemoveCommand( "AptQuitMenu::ExitMission" );
	TheAptPlayer->RemoveCommand( "AptQuitMenu::OptionsScreen" );
	TheAptPlayer->RemoveCommand( "AptQuitMenu::ReturnToGame" );
	TheAptPlayer->RemoveCommand( "AptQuitMenu::SaveMenu" );
	TheAptPlayer->RemoveCommand( "AptQuitMenu::LoadMenu" );

	if( m_hasPaused )
		TheGameLogic->setGamePaused( FALSE );
	else
		AptRemoveString( PAUSE_TEXT );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void AptQuitMenu::disableButton( const char *name )
{
	TheAptPlayer->CallFunction( m_level, "disableButton", std::vector<AsciiString>( 1, name ) );
}

//-------------------------------------------------------------------------------------------------
/** The first frame of the movie. Its buttons are not there yet, but it remembers which are disabled. */
//-------------------------------------------------------------------------------------------------
void AptQuitMenu::OnInitialized( const AsciiString& params )
{
	// The script of the movie runs before show() is done only if the player would load it at once.
	if( s_instance == NULL )
		return;

	// @todo In Zero Hour, this button is for surrendering here.
	if( TheGameLogic->isInMultiplayerGame() )
		s_instance->disableButton( "Restart" );

	// @todo There are no screens for these yet (AptSaveLoad.cpp, AptOptions.cpp). With them, saving and
	// loading has to be disabled only in replays, in games with others and during a cinematic.
	s_instance->disableButton( "Save" );
	s_instance->disableButton( "Load" );
	s_instance->disableButton( "Options" );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void AptQuitMenu::RestartMission( const AsciiString& params )
{
	hide();

	Int gameMode = TheGameLogic->getGameMode();
	AsciiString mapName = TheGlobalData->m_mapName;

	// A skirmish starts again with its own seed, which is also the one in the replay. All others use 0.
	Int seed = TheSkirmishGameInfo ? TheSkirmishGameInfo->getSeed() : 0;

	// The map of a saved game is the one in the folder of the saved games, but this needs the original.
	if( TheGameState->isInSaveDirectory( mapName ) )
		mapName = TheGameState->getPristineMapName();

	// end the current game
	AsciiString replayFile = TheRecorder->getCurrentReplayFilename();
	if( TheRecorder->getMode() == RECORDERMODETYPE_RECORD )
		TheRecorder->stopRecording();

	// These have to be read before the reset.
	Int rankPoints = TheGameLogic->getRankPointsToAddAtGameStart();
	GameDifficulty difficulty = TheScriptEngine->getGlobalDifficulty();
	Int fps = TheGameEngine->getFramesPerSecondLimit();

	TheGameLogic->clearGameData( FALSE );
	TheGameEngine->setQuitting( FALSE );

	if( replayFile.isNotEmpty() )
	{
		TheRecorder->playbackFile( replayFile );
	}
	else
	{
		TheWritableGlobalData->m_pendingFile = mapName;
		GameMessage *msg = TheMessageStream->appendMessage( GameMessage::MSG_NEW_GAME );
		msg->appendIntegerArgument( gameMode );
		msg->appendIntegerArgument( difficulty );
		msg->appendIntegerArgument( rankPoints );
		msg->appendIntegerArgument( fps );
		DEBUG_LOG(( "Restarting game mode %d, Diff=%d, RankPoints=%d\n", gameMode, difficulty, rankPoints ));
		InitRandom( seed );
	}
	TheInGameUI->setClientQuiet( TRUE );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void AptQuitMenu::ExitMission( const AsciiString& params )
{
	hide();

	// The others go on without this player.
	if( TheGameLogic->isInMultiplayerGame() && !(TheGameInfo && TheGameInfo->isSandbox()) )
	{
		GameMessage *msg = TheMessageStream->appendMessage( GameMessage::MSG_SELF_DESTRUCT );
		msg->appendBooleanArgument( TRUE );
	}
	TheMessageStream->appendMessage( GameMessage::MSG_CLEAR_GAME_DATA );
	TheInGameUI->setClientQuiet( TRUE );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void AptQuitMenu::ReturnToGame( const AsciiString& params )
{
	hide();
}

//-------------------------------------------------------------------------------------------------
/** @todo needs AptOptions.cpp. The button is disabled. */
//-------------------------------------------------------------------------------------------------
void AptQuitMenu::OptionsScreen( const AsciiString& params )
{
}

//-------------------------------------------------------------------------------------------------
/** @todo needs AptSaveLoad.cpp. The button is disabled. */
//-------------------------------------------------------------------------------------------------
void AptQuitMenu::SaveMenu( const AsciiString& params )
{
}

//-------------------------------------------------------------------------------------------------
/** @todo needs AptSaveLoad.cpp. The button is disabled. */
//-------------------------------------------------------------------------------------------------
void AptQuitMenu::LoadMenu( const AsciiString& params )
{
}

///////////////////////////////////////////////////////////////////////////////////////////////////
// PUBLIC FUNCTIONS ///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void AptQuitMenu::show( void )
{
	if( s_instance != NULL || TheAptPlayer == NULL )
		return;

	new AptQuitMenu;	// sets s_instance
	if( TheInGameUI )
		TheInGameUI->setQuitMenuVisible( TRUE );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void AptQuitMenu::hide( void )
{
	if( s_instance == NULL )
		return;

	delete s_instance;
	if( TheInGameUI )
		TheInGameUI->setQuitMenuVisible( FALSE );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void AptQuitMenu::toggle( void )
{
	if( s_instance != NULL )
	{
		hide();
		return;
	}

	if( TheGameLogic->isIntroMoviePlaying() || TheGameLogic->isLoadingMap() || TheScriptEngine->isGameEnding() )
		return;

	TheMouse->setCursor( Mouse::ARROW );
	HideDiplomacy();
	HideInGameChat();
	show();
}
