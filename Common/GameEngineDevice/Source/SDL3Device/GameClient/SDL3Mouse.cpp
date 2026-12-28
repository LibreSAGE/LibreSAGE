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

// SDL3Mouse.cpp //////////////////////////////////////////////////////////////
// The mouse from the events of SDL3, with the animated cursors of Data/Cursors (as Win32Mouse
// with the window messages).
///////////////////////////////////////////////////////////////////////////////

#include <SDL3/SDL_mouse.h>
#include <SDL3/SDL_timer.h>
#include <SDL3/SDL_video.h>

#include <stdio.h>

#include "Common/Debug.h"
#include "Common/File.h"
#include "Common/FileSystem.h"
#include "GameClient/Display.h"
#include "GameClient/GameClient.h"
#include "SDL3Device/GameClient/SDL3AnimatedCursor.h"
#include "SDL3Device/GameClient/SDL3Mouse.h"

SDL3Mouse *TheSDL3Mouse = NULL;

///////////////////////////////////////////////////////////////////////////////////////////////////
// PRIVATE FUNCTIONS //////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

//-------------------------------------------------------------------------------------------------
/** Read an animated cursor, as LoadCursorFromFile(). NULL if it can't. */
//-------------------------------------------------------------------------------------------------
static SDL3AnimatedCursor *loadAnimatedCursor( const char *path )
{
	File *file = TheFileSystem->openFile(path, File::READ | File::BINARY);
	if (file == NULL)
		return NULL;

	Int size = file->size();
	char *data = file->readEntireAndClose();
	if (data == NULL)
		return NULL;

	SDL3AnimatedCursor *cursor = NEW SDL3AnimatedCursor;
	Bool loaded = cursor->load(data, size) && cursor->createCursors();
	delete [] data;

	if (!loaded) {
		DEBUG_LOG(("loadAnimatedCursor: can't use %s: %s\n", path, SDL_GetError()));
		delete cursor;
		return NULL;
	}
	return cursor;
}

//-------------------------------------------------------------------------------------------------
/** The position of an event in the window in the pixels of the display, which renders at its
	* own resolution however large the window is. */
//-------------------------------------------------------------------------------------------------
static void toDisplayPosition( SDL_WindowID windowID, float x, float y, ICoord2D *pos )
{
	pos->x = (Int)x;
	pos->y = (Int)y;

	SDL_Window *window = SDL_GetWindowFromID(windowID);
	int width = 0;
	int height = 0;
	if (window == NULL || TheDisplay == NULL || !SDL_GetWindowSize(window, &width, &height) || width <= 0 || height <= 0)
		return;

	pos->x = (Int)(x * TheDisplay->getWidth() / width);
	pos->y = (Int)(y * TheDisplay->getHeight() / height);
}

//-------------------------------------------------------------------------------------------------
/** Get a mouse event from the buffer if available, we need to translate
	* from the SDL event meanings to our own internal mouse
	* structure */
//-------------------------------------------------------------------------------------------------
UnsignedByte SDL3Mouse::getMouseEvent( MouseIO *result, Bool flush )
{

	// if there is nothing here there is no event data to do
	if( m_eventBuffer[ m_nextGetIndex ].type == 0 )
		return MOUSE_NONE;

	// translate the SDL mouse event to our own system
	translateEvent( m_nextGetIndex, result );

	// remove this event from the buffer by setting the type to zero
	m_eventBuffer[ m_nextGetIndex ].type = 0;

	//
	// our next get index will now be advanced to the next index, wrapping at
	// the mad
	//
	m_nextGetIndex++;
	if( m_nextGetIndex >= Mouse::NUM_MOUSE_EVENTS )
		m_nextGetIndex = 0;

	// got event OK and all done with this one
	return MOUSE_OK;

}  // end getMouseEvent

//-------------------------------------------------------------------------------------------------
/** Translate an SDL mouse event to our own event info */
//-------------------------------------------------------------------------------------------------
void SDL3Mouse::translateEvent( UnsignedInt eventIndex, MouseIO *result )
{
	const SDL_Event& event = m_eventBuffer[ eventIndex ];
	UnsignedInt frame;

	//
	// get the current input frame from the client, if we don't have
	// a client (like in the GUI editor) we just use frame 1 so it
	// registers with the system
	//
	if( TheGameClient )
		frame = TheGameClient->getFrame();
	else
		frame = 1;

	// set these to defaults
	result->leftState = result->middleState = result->rightState = MBS_Up;
	result->leftFrame = result->middleFrame = result->rightFrame = 0;
	result->pos.x = result->pos.y = result->wheelPos = 0;

	// Time is the same for all events, in milliseconds as the time of a window message
	result->time = (UnsignedInt)SDL_NS_TO_MS( event.common.timestamp );

	switch( event.type )
	{

		// ------------------------------------------------------------------------
		case SDL_EVENT_MOUSE_BUTTON_DOWN:
		case SDL_EVENT_MOUSE_BUTTON_UP:
		{
			// as the window messages: every second click is a double click
			MouseButtonState state = MBS_Up;
			if( event.type == SDL_EVENT_MOUSE_BUTTON_DOWN )
				state = ( event.button.clicks % 2 == 0 ) ? MBS_DoubleClick : MBS_Down;

			if( event.button.button == SDL_BUTTON_LEFT )
			{
				result->leftState = state;
				result->leftFrame = frame;
			}
			else if( event.button.button == SDL_BUTTON_RIGHT )
			{
				result->rightState = state;
				result->rightFrame = frame;
			}
			else if( event.button.button == SDL_BUTTON_MIDDLE )
			{
				result->middleState = state;
				result->middleFrame = frame;
			}
			toDisplayPosition( event.button.windowID, event.button.x, event.button.y, &result->pos );
			break;

		}  // end button

		// ------------------------------------------------------------------------
		case SDL_EVENT_MOUSE_MOTION:
		{
			toDisplayPosition( event.motion.windowID, event.motion.x, event.motion.y, &result->pos );
			break;

		}  // end mouse move

		// ------------------------------------------------------------------------
		case SDL_EVENT_MOUSE_WHEEL:
		{
			// as WM_MOUSEWHEEL: 120 per notch, + is away from the user
			float y = event.wheel.y;
			if( event.wheel.direction == SDL_MOUSEWHEEL_FLIPPED )
				y = -y;
			result->wheelPos = (Int)( y * 120.0f );
			toDisplayPosition( event.wheel.windowID, event.wheel.mouse_x, event.wheel.mouse_y, &result->pos );
			break;

		}  // end mouse wheel

		// ------------------------------------------------------------------------
		default:
		{
			DEBUG_CRASH(( "translateEvent: Unknown SDL mouse event [%d]\n", event.type ));
			return;

		}  // end default

	}  // end switch on event type at event index in buffer

}  // end translateEvent

//-------------------------------------------------------------------------------------------------
/** Show the step of the animated cursor due now */
//-------------------------------------------------------------------------------------------------
void SDL3Mouse::showCursorFrame( void )
{
	if (m_animatedCursor == NULL)
		return;

	SDL_Cursor *frame = m_animatedCursor->getCursorAt(SDL_GetTicks() - m_animationStart);
	if (frame != NULL && frame != m_shownFrame) {
		SDL_SetCursor(frame);
		m_shownFrame = frame;
	}
}

///////////////////////////////////////////////////////////////////////////////////////////////////
// PUBLIC FUNCTIONS ///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
SDL3Mouse::SDL3Mouse( void )
{

	// zero our event list
	memset( &m_eventBuffer, 0, sizeof( m_eventBuffer ) );

	m_nextFreeIndex = 0;
	m_nextGetIndex = 0;
	m_currentSDLCursor = NONE;
	for (Int i=0; i<NUM_MOUSE_CURSORS; i++)
		for (Int j=0; j<MAX_2D_CURSOR_DIRECTIONS; j++)
			m_cursorResources[i][j]=NULL;
	m_directionFrame=0; //points up.
	m_lostFocus = FALSE;
	m_animatedCursor = NULL;
	m_animationStart = 0;
	m_shownFrame = NULL;

	TheSDL3Mouse = this;

}  // end SDL3Mouse

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
SDL3Mouse::~SDL3Mouse( void )
{

	for (Int i=0; i<NUM_MOUSE_CURSORS; i++)
		for (Int j=0; j<MAX_2D_CURSOR_DIRECTIONS; j++)
			delete m_cursorResources[i][j];

	// remove our global reference that was for the event loop only
	TheSDL3Mouse = NULL;

}  // end ~SDL3Mouse

//-------------------------------------------------------------------------------------------------
/** Initialize our device */
//-------------------------------------------------------------------------------------------------
void SDL3Mouse::init( void )
{

	// extending functionality
	Mouse::init();

	//
	// the events of SDL report the current cursor position and not deltas, our mouse
	// needs to process those positions as absolute and not relative
	//
	m_inputMovesAbsolute = TRUE;

}  // end int

//-------------------------------------------------------------------------------------------------
/** Reset */
//-------------------------------------------------------------------------------------------------
void SDL3Mouse::reset( void )
{

	// extend
	Mouse::reset();

}  // end reset

//-------------------------------------------------------------------------------------------------
/** Update, called once per frame */
//-------------------------------------------------------------------------------------------------
void SDL3Mouse::update( void )
{

	// extend
	Mouse::update();

	// Windows animates its cursors itself
	if (!m_lostFocus)
		showCursorFrame();

}  // end update

//-------------------------------------------------------------------------------------------------
/** Add an SDL mouse event to our input storage buffer */
//-------------------------------------------------------------------------------------------------
void SDL3Mouse::addSDLEvent( const SDL_Event *event )
{
	switch( event->type )
	{
		case SDL_EVENT_MOUSE_BUTTON_DOWN:
		case SDL_EVENT_MOUSE_BUTTON_UP:
		case SDL_EVENT_MOUSE_MOTION:
		case SDL_EVENT_MOUSE_WHEEL:
			break;
		default:
			return;
	}

	//
	// we can only add this event if our next free index does not already
	// have an event in it, if it does ... our buffer is full and this input
	// event will be lost
	//
	if( m_eventBuffer[ m_nextFreeIndex ].type != 0 )
		return;

	// add to this index
	m_eventBuffer[ m_nextFreeIndex ] = *event;

	// wrap index at max
	m_nextFreeIndex++;
	if( m_nextFreeIndex >= Mouse::NUM_MOUSE_EVENTS )
		m_nextFreeIndex = 0;

}  // end addSDLEvent

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void SDL3Mouse::setVisibility(Bool visible)
{
	//Extend
	Mouse::setVisibility(visible);

	//Maybe need to set cursor to force hiding of some cursors.
	SDL3Mouse::setCursor(getMouseCursor());
}

//-------------------------------------------------------------------------------------------------
/** Preload all the cursors we may need during the game, as Win32Mouse. */
//-------------------------------------------------------------------------------------------------
void SDL3Mouse::initCursorResources(void)
{
	for (Int cursor=FIRST_CURSOR; cursor<NUM_MOUSE_CURSORS; cursor++)
	{
		for (Int direction=0; direction<m_cursorInfo[cursor].numDirections; direction++)
		{	if (!m_cursorResources[cursor][direction] && !m_cursorInfo[cursor].textureName.isEmpty())
			{	//this cursor has never been loaded before.
				char resourcePath[256];
				//Check if this is a directional cursor
				if (m_cursorInfo[cursor].numDirections > 1)
					snprintf(resourcePath,sizeof(resourcePath),"data\\cursors\\%s%d.ANI",m_cursorInfo[cursor].textureName.str(),direction);
				else
					snprintf(resourcePath,sizeof(resourcePath),"data\\cursors\\%s.ANI",m_cursorInfo[cursor].textureName.str());

				m_cursorResources[cursor][direction]=loadAnimatedCursor(resourcePath);
				DEBUG_ASSERTCRASH(m_cursorResources[cursor][direction], ("MissingCursor %s\n",resourcePath));
			}
		}
	}
}

//-------------------------------------------------------------------------------------------------
/** Super basic simplistic cursor */
//-------------------------------------------------------------------------------------------------
void SDL3Mouse::setCursor( MouseCursor cursor )
{
	// extend
	Mouse::setCursor( cursor );

	if (m_lostFocus)
		return;	//stop messing with mouse cursor if we don't have focus.

	SDL3AnimatedCursor *animatedCursor = NULL;
	if (cursor >= FIRST_CURSOR && cursor < NUM_MOUSE_CURSORS && m_visible)
		animatedCursor = m_cursorResources[cursor][m_directionFrame];

	if (animatedCursor == NULL)
	{
		// as SetCursor(NULL)
		SDL_HideCursor();
		m_animatedCursor = NULL;
		m_shownFrame = NULL;
	}
	else
	{
		// the game sets its cursor again and again: restart the animation only for another one
		if (animatedCursor != m_animatedCursor)
		{
			m_animatedCursor = animatedCursor;
			m_animationStart = SDL_GetTicks();
			m_shownFrame = NULL;
		}
		showCursorFrame();
		SDL_ShowCursor();
	}

	// save current cursor
	m_currentSDLCursor=m_currentCursor = cursor;

}  // end setCursor

//-------------------------------------------------------------------------------------------------
/** Capture the mouse to our application (Win32Mouse doesn't either) */
//-------------------------------------------------------------------------------------------------
void SDL3Mouse::capture( void )
{

}  // end capture

//-------------------------------------------------------------------------------------------------
/** Release the mouse capture for our app window */
//-------------------------------------------------------------------------------------------------
void SDL3Mouse::releaseCapture( void )
{

}  // end releaseCapture
