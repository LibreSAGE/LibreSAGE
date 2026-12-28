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

// SDL3Keyboard.h /////////////////////////////////////////////////////////////
// The keyboard from the events of SDL3 (as DirectInputKeyboard). The keys are the scan codes
// DirectInput reports (KeyDefs.h), whatever the layout. The typed text goes to the IME
// manager's window, as WM_CHAR does through the IME manager on Windows.
///////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef __SDL3KEYBOARD_H_
#define __SDL3KEYBOARD_H_

#include <SDL3/SDL_events.h>

#include "GameClient/Keyboard.h"

class SDL3Keyboard : public Keyboard
{

public:

	SDL3Keyboard( void );
	virtual ~SDL3Keyboard( void );

	// extend methods from the base class
	virtual void init( void );		///< initialize the keyboard, extending init functionality
	virtual void reset( void );		///< Reset the keybaord system
	virtual void update( void );  ///< update call, extending update functionality
	virtual Bool getCapsState( void );		///< get state of caps lock key, return TRUE if down

	/// add a keyboard event from SDL's event queue
	void addSDLEvent( const SDL_Event *event );

	/// The key of KeyDefs.h (the DirectInput scan code) of an SDL scan code, KEY_NONE if none.
	static UnsignedByte keyFromScancode( SDL_Scancode scancode );

protected:

	// extended methods from the base class
	virtual void getKey( KeyboardIO *key );  ///< get a single key event

	enum { KEYBOARD_BUFFER_SIZE = 256 };	///< as the buffer of DirectInputKeyboard
	KeyboardIO m_keyBuffer[ KEYBOARD_BUFFER_SIZE ];
	UnsignedInt m_nextFreeIndex;	///< insert new keys at this index
	UnsignedInt m_nextGetIndex;		///< getKey() takes them from this index
	UnsignedInt m_numKeys;				///< keys in the buffer
	UnsignedInt m_sequence;				///< order of the keys, as DirectInput's sequence

};  // end class SDL3Keyboard

/// The keyboard of SDL3GameClient, which SDL3GameEngine gives the keyboard events of SDL.
extern SDL3Keyboard *TheSDL3Keyboard;

#endif // __SDL3KEYBOARD_H_
