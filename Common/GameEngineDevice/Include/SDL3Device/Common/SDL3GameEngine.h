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

// SDL3GameEngine.h ///////////////////////////////////////////////////////////
// The game engine with the window, the events and the files of SDL3 (as Win32GameEngine). Its
// event loop does what WndProc() of WinMain does for Win32GameEngine.
///////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef __SDL3GAMEENGINE_H_
#define __SDL3GAMEENGINE_H_

#include "Common/GameEngine.h"
#include "GameLogic/GameLogic.h"
#include "GameNetwork/NetworkInterface.h"
#ifdef RTS_MINIAUDIO
#include "MiniAudioDevice/MiniAudioManager.h"
#else
#include "MilesAudioDevice/MilesAudioManager.h"
#endif
#include "SDL3Device/Common/SDL3BIGFileSystem.h"
#include "SDL3Device/Common/SDL3LocalFileSystem.h"
#include "SDL3Device/GameClient/SDL3GameClient.h"
#include "W3DDevice/Common/W3DModuleFactory.h"
#include "W3DDevice/GameLogic/W3DGameLogic.h"
#include "W3DDevice/GameClient/W3DParticleSys.h"
#include "W3DDevice/Common/W3DFunctionLexicon.h"
#include "W3DDevice/Common/W3DRadar.h"
#include "W3DDevice/Common/W3DThingFactory.h"

struct SDL_Window;

/// The window of the game, created by main.
extern SDL_Window *ApplicationWindow;

class SDL3GameEngine : public GameEngine
{
public:

	SDL3GameEngine();
	virtual ~SDL3GameEngine();

	virtual void init( void );															///< initialization
	virtual void reset( void );															///< reset engine
	virtual void update( void );														///< update the game engine
	virtual void serviceWindowsOS( void );									///< handle the events of SDL

protected:

	virtual GameLogic *createGameLogic( void );							///< factory for game logic
	virtual GameClient *createGameClient( void );						///< factory for game client
	virtual ModuleFactory *createModuleFactory( void );			///< factory for creating modules
	virtual ThingFactory *createThingFactory( void );				///< factory for the thing factory
	virtual FunctionLexicon *createFunctionLexicon( void ); ///< factory for function lexicon
	virtual LocalFileSystem *createLocalFileSystem( void ); ///< factory for local file system
	virtual ArchiveFileSystem *createArchiveFileSystem( void );	///< factory for archive file system
	virtual NetworkInterface *createNetwork( void );				///< Factory for the network
	virtual Radar *createRadar( void );											///< Factory for radar
	virtual WebBrowser *createWebBrowser( void );						///< Factory for embedded browser
	virtual AudioManager *createAudioManager( void );				///< Factory for audio device
	virtual ParticleSystemManager* createParticleSystemManager( void );

	/// the window got or lost the focus (WM_SETFOCUS, WM_KILLFOCUS, WM_ACTIVATE, WM_ACTIVATEAPP)
	void setFocus( Bool focus );
	/// the user closes the window (WM_CLOSE)
	void closeWindow( void );

};  // end SDL3GameEngine

// INLINE -----------------------------------------------------------------------------------------
inline GameLogic *SDL3GameEngine::createGameLogic( void ) { return NEW W3DGameLogic; }
inline GameClient *SDL3GameEngine::createGameClient( void ) { return NEW SDL3GameClient; }
inline ModuleFactory *SDL3GameEngine::createModuleFactory( void ) { return NEW W3DModuleFactory; }
inline ThingFactory *SDL3GameEngine::createThingFactory( void ) { return NEW W3DThingFactory; }
inline FunctionLexicon *SDL3GameEngine::createFunctionLexicon( void ) { return NEW W3DFunctionLexicon; }
inline LocalFileSystem *SDL3GameEngine::createLocalFileSystem( void ) { return NEW SDL3LocalFileSystem; }
inline ArchiveFileSystem *SDL3GameEngine::createArchiveFileSystem( void ) { return NEW SDL3BIGFileSystem; }
inline ParticleSystemManager* SDL3GameEngine::createParticleSystemManager( void ) { return NEW W3DParticleSystemManager; }

inline NetworkInterface *SDL3GameEngine::createNetwork( void ) { return NetworkInterface::createNetwork(); }
inline Radar *SDL3GameEngine::createRadar( void ) { return NEW W3DRadar; }
// the embedded browser is a COM control of Windows; the game does without (TheWebBrowser NULL)
inline WebBrowser *SDL3GameEngine::createWebBrowser( void ) { return NULL; }
#ifdef RTS_MINIAUDIO
inline AudioManager *SDL3GameEngine::createAudioManager( void ) { return NEW MiniAudioManager; }
#else
inline AudioManager *SDL3GameEngine::createAudioManager( void ) { return NEW MilesAudioManager; }
#endif

#endif  // end __SDL3GAMEENGINE_H_
