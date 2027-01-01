/*
**	Command & Conquer Generals(tm)
**	Command & Conquer Generals Zero Hour(tm)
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

// SDL3GameEngine.cpp /////////////////////////////////////////////////////////
// The game engine with the window, the events and the files of SDL3 (as Win32GameEngine). Its
// event loop does what WndProc() of WinMain does for Win32GameEngine.
///////////////////////////////////////////////////////////////////////////////

#include <SDL3/SDL_events.h>
#include <SDL3/SDL_keyboard.h>
#include <SDL3/SDL_timer.h>
#include <SDL3/SDL_video.h>
#include <stdlib.h>

#include "SDL3Device/Common/SDL3GameEngine.h"
#include "Common/AudioAffect.h"
#include "Common/GameAudio.h"
#include "Common/MessageStream.h"
#include "GameClient/Keyboard.h"
#include "GameNetwork/LANAPICallbacks.h"

//-------------------------------------------------------------------------------------------------
/** Constructor for SDL3GameEngine */
//-------------------------------------------------------------------------------------------------
SDL3GameEngine::SDL3GameEngine()
{
}

//-------------------------------------------------------------------------------------------------
/** Destructor for SDL3GameEngine */
//-------------------------------------------------------------------------------------------------
SDL3GameEngine::~SDL3GameEngine()
{
	if (ApplicationWindow != NULL)
		SDL_StopTextInput(ApplicationWindow);
}

//-------------------------------------------------------------------------------------------------
/** Initialize the game engine */
//-------------------------------------------------------------------------------------------------
void SDL3GameEngine::init( void )
{

	// extending functionality
	GameEngine::init();

	// the typed text, which Windows sends as WM_CHAR
	if (ApplicationWindow != NULL)
		SDL_StartTextInput(ApplicationWindow);

}  // end init

//-------------------------------------------------------------------------------------------------
/** Reset the system */
//-------------------------------------------------------------------------------------------------
void SDL3GameEngine::reset( void )
{

	// extending functionality
	GameEngine::reset();

}  // end reset

//-------------------------------------------------------------------------------------------------
/** Update the game engine by updating the GameClient and
	* GameLogic singletons. */
//-------------------------------------------------------------------------------------------------
void SDL3GameEngine::update( void )
{

	// call the engine normal update
	GameEngine::update();

	if (ApplicationWindow && (SDL_GetWindowFlags(ApplicationWindow) & SDL_WINDOW_MINIMIZED)) {
		while (ApplicationWindow && (SDL_GetWindowFlags(ApplicationWindow) & SDL_WINDOW_MINIMIZED)) {
			// We are alt-tabbed out here.  Sleep a bit, & process windows
			// so that we can become un-alt-tabbed out.
			SDL_Delay(5);
			serviceWindowsOS();

			if (TheLAN != NULL) {
				// BGC - need to update TheLAN so we can process and respond to other
				// people's messages who may not be alt-tabbed out like we are.
				TheLAN->setIsActive(isActive());
				TheLAN->update();
			}

			// If we are running a multiplayer game, keep running the logic.
			// There is code in the client to skip client redraw if we are
			// iconic.  jba.
			if (TheGameEngine->getQuitting() || TheGameLogic->isInInternetGame() || TheGameLogic->isInLanGame()) {
				break; // keep running.
			}
		}

		// When we are alt-tabbed out... the MilesAudioManager seems to go into a coma sometimes
		// and not regain focus properly when we come back. This seems to wake it up nicely.
		AudioAffect aa = (AudioAffect)0x10;
		TheAudio->setVolume(TheAudio->getVolume( aa ), aa );

	}

	// allow windows to perform regular windows maintenance stuff like msgs
	serviceWindowsOS();

}  // end update

//-------------------------------------------------------------------------------------------------
/** The window got or lost the focus: what WndProc() does for WM_SETFOCUS, WM_KILLFOCUS,
	* WM_ACTIVATE and WM_ACTIVATEAPP */
//-------------------------------------------------------------------------------------------------
void SDL3GameEngine::setFocus( Bool focus )
{
	// reset the state of our keyboard cause we haven't been paying
	// attention to the keys while focus was away
	if (TheKeyboard)
		TheKeyboard->resetKeys();

	if (TheSDL3Mouse)
		TheSDL3Mouse->lostFocus(!focus);

	if (focus) {
		if (TheMouse)
			TheMouse->setMouseLimits();
		if (TheAudio)
			TheAudio->regainFocus();
	} else {
		if (TheAudio)
			TheAudio->loseFocus();
	}

	if (focus != isActive()) {
		setIsActive(focus);
		if (focus && TheSDL3Mouse) {
			//restore mouse cursor to our custom version.
			TheSDL3Mouse->setCursor(TheSDL3Mouse->getMouseCursor());
		}
	}
}

//-------------------------------------------------------------------------------------------------
/** The user closes the window: what WndProc() does for WM_CLOSE */
//-------------------------------------------------------------------------------------------------
void SDL3GameEngine::closeWindow( void )
{
#ifdef RTS_GAME_GENERALS
	checkAbnormalQuitting();
	reset();
	setQuitting(TRUE);
	_exit(EXIT_SUCCESS);
#else
	if (!getQuitting()) {
		//user is exiting without using the menus

		//This method didn't work in cinematics because we don't process messages.
		//But it's the cleanest way to exit that's similar to using menus.
		TheMessageStream->appendMessage(GameMessage::MSG_META_DEMO_INSTANT_QUIT);
	}
#endif
}

//-------------------------------------------------------------------------------------------------
/** This function may be called from within this application to let
  * SDL do its event processing.  Presumeably
	* we would call this at least once each time around the game loop to keep
	* the events from backing up */
//-------------------------------------------------------------------------------------------------
void SDL3GameEngine::serviceWindowsOS( void )
{
	SDL_Event event;
	while (SDL_PollEvent(&event)) {
		switch (event.type) {
			case SDL_EVENT_MOUSE_BUTTON_DOWN:
			case SDL_EVENT_MOUSE_BUTTON_UP:
			case SDL_EVENT_MOUSE_MOTION:
			case SDL_EVENT_MOUSE_WHEEL:
				if (TheSDL3Mouse)
					TheSDL3Mouse->addSDLEvent(&event);
				break;

			case SDL_EVENT_KEY_DOWN:
			case SDL_EVENT_KEY_UP:
			case SDL_EVENT_TEXT_INPUT:
				if (TheSDL3Keyboard)
					TheSDL3Keyboard->addSDLEvent(&event);
				break;

			case SDL_EVENT_WINDOW_FOCUS_GAINED:
				setFocus(TRUE);
				break;

			case SDL_EVENT_WINDOW_FOCUS_LOST:
				setFocus(FALSE);
				break;

			// the last window closed, or the process is told to end
			case SDL_EVENT_QUIT:
				closeWindow();
				break;

			// WM_QUERYENDSESSION
			case SDL_EVENT_TERMINATING:
				closeWindow();
				break;

			default:
				break;
		}
	}
}  // end ServiceWindowsOS
