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

// SDL3Main.cpp ///////////////////////////////////////////////////////////////
// Entry point of both games with the window of SDL3 (RTS_SDL3), as WinMain.cpp of each game.
// What WndProc() does there is in the event loop of SDL3GameEngine.
///////////////////////////////////////////////////////////////////////////////

// SYSTEM INCLUDES ////////////////////////////////////////////////////////////
#define WIN32_LEAN_AND_MEAN  // only bare bones windows stuff wanted
#include <windows.h>
#include <stdlib.h>
#ifdef _WINDOWS
#include <crtdbg.h>
#include <eh.h>
#else
#include <unistd.h>
#endif

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>  // WinMain() on Windows, which calls our main()

// USER INCLUDES //////////////////////////////////////////////////////////////
#include "Lib/BaseType.h"
#include "Common/CriticalSection.h"
#include "Common/Debug.h"
#include "Common/GameEngine.h"
#include "Common/GameMemory.h"
#include "Common/MessageStream.h"
#include "Common/Registry.h"
#include "Common/StackDump.h"
#include "Common/Version.h"
#include "SDL3Device/Common/SDL3BIGFileSystem.h"
#include "SDL3Device/Common/SDL3GameEngine.h"
#include "BuildVersion.h"
#include "GeneratedVersion.h"

#if defined(RTS_GAME_ZEROHOUR) && defined(_PROFILE)
#include <rts/profile.h>
#endif

// GLOBALS ////////////////////////////////////////////////////////////////////
SDL_Window *ApplicationWindow = NULL;  ///< our application window
HINSTANCE ApplicationHInstance = NULL;  ///< our application instance
HWND ApplicationHWnd = NULL;  ///< the handle of ApplicationWindow, for the renderer and the engine
#ifdef W3D_GAME_CLIENT_WIN32_DEVICES
Win32Mouse *TheWin32Mouse = NULL;  ///< W3DGameClient names it; the mouse is TheSDL3Mouse
#endif

const Char *g_strFile = "data\\Generals.str";
const Char *g_csfFile = "data\\%s\\Generals.csf";
static char noAppPrefix[] = "";
char *gAppPrefix = noAppPrefix; /// So WB can have a different debug log file name.

#define GENERALS_GUID "685EAFF2-3216-4265-B047-251C5F4B82F3"
#define GAME_TITLE "Command and Conquer Generals"
#define DEFAULT_XRESOLUTION 800
#define DEFAULT_YRESOLUTION 600

// Necessary to allow memory managers and such to have useful critical sections
static CriticalSection critSec1, critSec2, critSec3, critSec4, critSec5;

// setDataDirectory ===========================================================
/** Make a folder (UTF-8, as everything from SDL) the working directory. */
//=============================================================================
static Bool setDataDirectory( const char *directory )
{
#ifdef _WINDOWS
	WCHAR *wide = (WCHAR *)SDL_iconv_string("UTF-16LE", "UTF-8", directory, SDL_strlen(directory) + 1);
	Bool changed = wide != NULL && ::SetCurrentDirectoryW(wide);
	SDL_free(wide);
	return changed;
#else
	return chdir(directory) == 0;
#endif
}

// drawLoadingScreen ==========================================================
/** Show the splash image until the renderer takes the window over. */
//=============================================================================
static void drawLoadingScreen( void )
{
	SDL_Surface *image = NULL;

	// Force "splash image" to be loaded from a file, not a resource so same exe can be used in different localizations.
#if defined(RTS_GAME_ZEROHOUR) && (defined(_DEBUG) || defined(_INTERNAL) || defined(_PROFILE))
	// check both localized directory and root dir; in release, the file only ever lives in the root dir
	char filePath[_MAX_PATH];
	SDL_snprintf(filePath, sizeof(filePath), "Data/%s/Install_Final.bmp", GetRegistryLanguage().str());
	image = SDL_LoadBMP(filePath);
#endif
	if (image == NULL)
		image = SDL_LoadBMP("Install_Final.bmp");
	if (image == NULL)
		return;

	SDL_Surface *surface = SDL_GetWindowSurface(ApplicationWindow);
	if (surface != NULL)
	{
		SDL_BlitSurface(image, NULL, surface, NULL);
		SDL_UpdateWindowSurface(ApplicationWindow);
		// the window belongs to Direct3D from now on; the image stays until it draws
		SDL_DestroyWindowSurface(ApplicationWindow);
	}
	SDL_DestroySurface(image);
}

// initializeAppWindow ========================================================
/** Create the application window. */
//=============================================================================
static Bool initializeAppWindow( Bool runWindowed )
{
	// The renderer sets the size of the window to the resolution of the game through its
	// handle. SDL holds a window that is not resizable at the size it was created with.
	SDL_WindowFlags flags = SDL_WINDOW_RESIZABLE;

	// Full screen is up to Direct3D, which changes the display mode for the window.
	if (!runWindowed)
		flags |= SDL_WINDOW_BORDERLESS | SDL_WINDOW_ALWAYS_ON_TOP;

#ifndef _WINDOWS
	// DXVK presents through Vulkan, and finds the window through SDL.
	flags |= SDL_WINDOW_VULKAN;
	SDL_setenv_unsafe("DXVK_WSI_DRIVER", "SDL3", 1);
#endif

	// Draw the splash image without a renderer of SDL, which could replace the window.
	SDL_SetHint(SDL_HINT_FRAMEBUFFER_ACCELERATION, "0");

	SDL_PropertiesID properties = SDL_CreateProperties();
	SDL_SetStringProperty(properties, SDL_PROP_WINDOW_CREATE_TITLE_STRING, GAME_TITLE);
	SDL_SetNumberProperty(properties, SDL_PROP_WINDOW_CREATE_X_NUMBER, SDL_WINDOWPOS_CENTERED);
	SDL_SetNumberProperty(properties, SDL_PROP_WINDOW_CREATE_Y_NUMBER, SDL_WINDOWPOS_CENTERED);
	SDL_SetNumberProperty(properties, SDL_PROP_WINDOW_CREATE_WIDTH_NUMBER, DEFAULT_XRESOLUTION);
	SDL_SetNumberProperty(properties, SDL_PROP_WINDOW_CREATE_HEIGHT_NUMBER, DEFAULT_YRESOLUTION);
	SDL_SetNumberProperty(properties, SDL_PROP_WINDOW_CREATE_FLAGS_NUMBER, (Sint64)flags);
	ApplicationWindow = SDL_CreateWindowWithProperties(properties);
	SDL_DestroyProperties(properties);
	if (ApplicationWindow == NULL)
		return false;

#ifdef _WINDOWS
	// Windows limits a resizable window to the size of the screen, frame included, unless it has
	// a maximum of its own: a resolution as large as the screen would not fit into the window.
	SDL_SetWindowMaximumSize(ApplicationWindow, 16384, 16384);

	ApplicationHInstance = ::GetModuleHandle(NULL);
	ApplicationHWnd = (HWND)SDL_GetPointerProperty(SDL_GetWindowProperties(ApplicationWindow),
		SDL_PROP_WINDOW_WIN32_HWND_POINTER, NULL);
#else
	// DXVK Native's window handles are the windows of SDL
	ApplicationHWnd = (HWND)ApplicationWindow;
#endif
	if (ApplicationHWnd == NULL)
		return SDL_SetError("The window has no native handle.");

	drawLoadingScreen();
	return true;
}

// isFirstInstance ============================================================
/** Is this the only running game? Holds a named mutex until the process ends. */
//=============================================================================
static Bool isFirstInstance( void )
{
#ifdef _WINDOWS
	//Create a mutex with a unique name to Generals in order to determine if
	//our app is already running.
	//WARNING: DO NOT use this number for any other application except Generals.
	HANDLE mutex = ::CreateMutexA(NULL, FALSE, GENERALS_GUID);
	if (::GetLastError() == ERROR_ALREADY_EXISTS)
	{
		if (mutex != NULL)
			::CloseHandle(mutex);
		return false;
	}
#endif
	/// @todo Unix: a lock file
	return true;
}

// runGame ====================================================================
/** What WinMain() does: the window, the memory manager, then the game until it quits.
	* Returns the exit code. */
//=============================================================================
static int runGame( int argc, char **argv )
{
	// The game's data folder: -dir <folder>, or else the folder of the executable. Read here,
	// before the engine loads the .big files; the engine's command line skips it.
	// Zero Hour also reads the data of the original Generals from its folder: -basedir
	// <folder>, or else the registry's InstallPath.
	const char *dataDirectory = SDL_GetBasePath();
	Bool runWindowed = false;
	for (int arg = 1; arg < argc; ++arg)
	{
		// the window is created before the engine reads its command line
		if (SDL_strcasecmp(argv[arg], "-win") == 0)
			runWindowed = true;
		else if (arg + 1 < argc && SDL_strcasecmp(argv[arg], "-dir") == 0)
			dataDirectory = argv[++arg];
#ifdef RTS_GAME_ZEROHOUR
		else if (arg + 1 < argc && SDL_strcasecmp(argv[arg], "-basedir") == 0)
			SDL3BIGFileSystem::setGeneralsDirectory(argv[++arg]);
#endif
	}
	if (dataDirectory != NULL && !setDataDirectory(dataDirectory))
	{
		char message[_MAX_PATH + 64];
		SDL_snprintf(message, sizeof(message), "The data folder \"%s\" cannot be opened.", dataDirectory);
		SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, GAME_TITLE, message, NULL);
		return 1;
	}

#if defined(_WINDOWS) && defined(_DEBUG)
	// Turn on Memory heap tracking
	int tmpFlag = _CrtSetDbgFlag( _CRTDBG_REPORT_FLAG );
	tmpFlag |= (_CRTDBG_LEAK_CHECK_DF|_CRTDBG_ALLOC_MEM_DF);
	tmpFlag &= ~_CRTDBG_CHECK_CRT_DF;
	_CrtSetDbgFlag( tmpFlag );
#endif

	if (!SDL_Init(SDL_INIT_VIDEO) || !initializeAppWindow(runWindowed))
	{
		SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, GAME_TITLE, SDL_GetError(), NULL);
		return 1;
	}

	// start the log
	DEBUG_INIT(DEBUG_FLAGS_DEFAULT);
	initMemoryManager();

	// Set up version info
	TheVersion = NEW Version;
	TheVersion->setVersion(VERSION_MAJOR, VERSION_MINOR, VERSION_BUILDNUM, VERSION_LOCALBUILDNUM,
		AsciiString(VERSION_BUILDUSER), AsciiString(VERSION_BUILDLOC),
		AsciiString(__TIME__), AsciiString(__DATE__));

	Bool firstInstance = isFirstInstance();
	if (firstInstance)
	{
		DEBUG_LOG(("CRC message is %d\n", GameMessage::MSG_LOGIC_CRC));

		// run the game main loop
		GameMain(argc, argv);
	}
	else
	{
		DEBUG_LOG(("Generals is already running...Bail!\n"));
	}

	delete TheVersion;
	TheVersion = NULL;

	if (firstInstance)
	{
#ifdef MEMORYPOOL_DEBUG
		TheMemoryPoolFactory->debugMemoryReport(REPORT_POOLINFO | REPORT_POOL_OVERFLOW | REPORT_SIMPLE_LEAKS, 0, 0);
#endif
#if defined(_DEBUG) || defined(_INTERNAL)
		TheMemoryPoolFactory->memoryPoolUsageReport("AAAMemStats");
#endif
	}

	// close the log
	shutdownMemoryManager();
	DEBUG_SHUTDOWN();
	return 0;
}

// main =======================================================================
/** Application entry point */
//=============================================================================
int main( int argc, char **argv )
{
	int exitCode = 0;

#if defined(RTS_GAME_ZEROHOUR) && defined(_PROFILE)
	Profile::StartRange("init");
#endif

	try {

#ifdef _WINDOWS
		_set_se_translator( DumpExceptionInfo ); // Hook that allows stack trace.
#endif

#ifdef RTS_GAME_GENERALS
		TheAsciiStringCriticalSection = &critSec1;
#endif
		TheUnicodeStringCriticalSection = &critSec2;
		TheDmaCriticalSection = &critSec3;
		TheMemoryPoolCriticalSection = &critSec4;
		TheDebugLogCriticalSection = &critSec5;

		exitCode = runGame(argc, argv);
	}
	catch (...)
	{

	}

	ApplicationHWnd = NULL;
	if (ApplicationWindow != NULL)
	{
		SDL_DestroyWindow(ApplicationWindow);
		ApplicationWindow = NULL;
	}
	SDL_Quit();

#ifdef RTS_GAME_GENERALS
	TheAsciiStringCriticalSection = NULL;
#endif
	TheUnicodeStringCriticalSection = NULL;
	TheDmaCriticalSection = NULL;
	TheMemoryPoolCriticalSection = NULL;

	return exitCode;

}  // end main

// CreateGameEngine ===========================================================
/** Create the SDL3 game engine we're going to use */
//=============================================================================
GameEngine *CreateGameEngine( void )
{
	SDL3GameEngine *engine;

	engine = NEW SDL3GameEngine;
	//game engine may not have existed when app got focus so make sure it
	//knows about current focus state.
	engine->setIsActive((SDL_GetWindowFlags(ApplicationWindow) & SDL_WINDOW_INPUT_FOCUS) != 0);

	return engine;

}  // end CreateGameEngine
