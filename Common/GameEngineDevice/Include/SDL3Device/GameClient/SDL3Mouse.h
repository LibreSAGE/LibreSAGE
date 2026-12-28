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

// SDL3Mouse.h ////////////////////////////////////////////////////////////////
// The mouse from the events of SDL3, with the animated cursors of Data/Cursors (as Win32Mouse
// with the window messages).
///////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef __SDL3MOUSE_H_
#define __SDL3MOUSE_H_

#include <SDL3/SDL_events.h>

#include "GameClient/Mouse.h"

class SDL3AnimatedCursor;

class SDL3Mouse : public Mouse
{

public:

	SDL3Mouse( void );
	virtual ~SDL3Mouse( void );

	virtual void init( void );		///< init mouse, extend this functionality, do not replace
	virtual void reset( void );		///< reset the system
	virtual void update( void );	///< update
	virtual void initCursorResources(void);	///< load the animated cursors of Data/Cursors

	virtual void setCursor( MouseCursor cursor );		///< set mouse cursor
	virtual void capture( void );										///< capture the mouse
	virtual void releaseCapture( void );						///< release mouse capture

	virtual void setVisibility(Bool visible);

	/// add a mouse event from SDL's event queue
	void addSDLEvent( const SDL_Event *event );
	void lostFocus (Bool state) { m_lostFocus = state;}

protected:

	/// get the next event available in the buffer
	virtual UnsignedByte getMouseEvent( MouseIO *result, Bool flush );

	/// translate an SDL mouse event to our own info
	void translateEvent( UnsignedInt eventIndex, MouseIO *result );

	/// show the step of the animated cursor due now
	void showCursorFrame( void );

	/// this is our buffer of events that we receive from SDL's event queue
	SDL_Event m_eventBuffer[ Mouse::NUM_MOUSE_EVENTS ];
	UnsignedInt m_nextFreeIndex;  ///< insert new events at this index
	UnsignedInt m_nextGetIndex;  /** events retrieved through getMouseEvent
															 will come from this index, then it will be
															 incremented to the next index */
	MouseCursor m_currentSDLCursor;	///< keep track of last cursor image set
	Int m_directionFrame;	///< current frame of directional cursor (frome 0 points up).
	Bool m_lostFocus;		///< flag if window has lost focues and mouse should stop being updated.

	SDL3AnimatedCursor *m_cursorResources[ Mouse::NUM_MOUSE_CURSORS ][ MAX_2D_CURSOR_DIRECTIONS ];
	SDL3AnimatedCursor *m_animatedCursor;	///< the cursor shown, NULL if hidden
	Uint64 m_animationStart;	///< when it was set, in milliseconds of SDL_GetTicks()
	SDL_Cursor *m_shownFrame;	///< the frame of it shown
};

/// The mouse of SDL3GameClient, which SDL3GameEngine gives the mouse events of SDL.
extern SDL3Mouse *TheSDL3Mouse;

#endif // __SDL3MOUSE_H_
