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

// SDL3Keyboard.cpp ///////////////////////////////////////////////////////////
// The keyboard from the events of SDL3 (as DirectInputKeyboard). The keys are the scan codes
// DirectInput reports (KeyDefs.h), whatever the layout. The typed text goes to the IME
// manager's window, as WM_CHAR does through the IME manager on Windows.
///////////////////////////////////////////////////////////////////////////////

#include <SDL3/SDL_endian.h>
#include <SDL3/SDL_keyboard.h>
#include <SDL3/SDL_stdinc.h>

#include "Common/Debug.h"
#include "GameClient/GameWindowManager.h"
#include "GameClient/IMEManager.h"
#include "GameClient/KeyDefs.h"
#include "SDL3Device/GameClient/SDL3Keyboard.h"

SDL3Keyboard *TheSDL3Keyboard = NULL;

///////////////////////////////////////////////////////////////////////////////
// PRIVATE FUNCTIONS //////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////

//-------------------------------------------------------------------------------------------------
/** Give a character to the window of the IME manager, as its WM_CHAR does: the text entry
	* that has the focus. */
//-------------------------------------------------------------------------------------------------
static void sendCharToIMEWindow( WideChar ch )
{
	if (TheIMEManager == NULL || TheWindowManager == NULL)
		return;

	GameWindow *window = TheIMEManager->getWindow();
	if (window != NULL && (ch >= 32 || ch == '\r'))
		TheWindowManager->winSendInputMsg( window, GWM_IME_CHAR, ch, 0 );
}

//-------------------------------------------------------------------------------------------------
/** Give typed text (UTF-8) to the window of the IME manager, one UTF-16 unit at a time as
	* WM_CHAR. */
//-------------------------------------------------------------------------------------------------
static void sendTextToIMEWindow( const char *text )
{
	if (text == NULL || text[0] == 0 || TheIMEManager == NULL || TheIMEManager->getWindow() == NULL)
		return;

#if SDL_BYTEORDER == SDL_LIL_ENDIAN
	const char *encoding = "UTF-16LE";
#else
	const char *encoding = "UTF-16BE";
#endif
	WideChar *chars = (WideChar *)SDL_iconv_string(encoding, "UTF-8", text, SDL_strlen(text) + 1);
	if (chars == NULL)
		return;

	for (const WideChar *ch = chars; *ch != 0; ++ch)
		sendCharToIMEWindow( *ch );

	SDL_free(chars);
}

///////////////////////////////////////////////////////////////////////////////
// PUBLIC FUNCTIONS ///////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
UnsignedByte SDL3Keyboard::keyFromScancode( SDL_Scancode scancode )
{
	switch( scancode )
	{
		case SDL_SCANCODE_ESCAPE:				return KEY_ESC;
		case SDL_SCANCODE_1:						return KEY_1;
		case SDL_SCANCODE_2:						return KEY_2;
		case SDL_SCANCODE_3:						return KEY_3;
		case SDL_SCANCODE_4:						return KEY_4;
		case SDL_SCANCODE_5:						return KEY_5;
		case SDL_SCANCODE_6:						return KEY_6;
		case SDL_SCANCODE_7:						return KEY_7;
		case SDL_SCANCODE_8:						return KEY_8;
		case SDL_SCANCODE_9:						return KEY_9;
		case SDL_SCANCODE_0:						return KEY_0;
		case SDL_SCANCODE_MINUS:				return KEY_MINUS;
		case SDL_SCANCODE_EQUALS:				return KEY_EQUAL;
		case SDL_SCANCODE_BACKSPACE:		return KEY_BACKSPACE;
		case SDL_SCANCODE_TAB:					return KEY_TAB;
		case SDL_SCANCODE_Q:						return KEY_Q;
		case SDL_SCANCODE_W:						return KEY_W;
		case SDL_SCANCODE_E:						return KEY_E;
		case SDL_SCANCODE_R:						return KEY_R;
		case SDL_SCANCODE_T:						return KEY_T;
		case SDL_SCANCODE_Y:						return KEY_Y;
		case SDL_SCANCODE_U:						return KEY_U;
		case SDL_SCANCODE_I:						return KEY_I;
		case SDL_SCANCODE_O:						return KEY_O;
		case SDL_SCANCODE_P:						return KEY_P;
		case SDL_SCANCODE_LEFTBRACKET:	return KEY_LBRACKET;
		case SDL_SCANCODE_RIGHTBRACKET:	return KEY_RBRACKET;
		case SDL_SCANCODE_RETURN:				return KEY_ENTER;
		case SDL_SCANCODE_LCTRL:				return KEY_LCTRL;
		case SDL_SCANCODE_A:						return KEY_A;
		case SDL_SCANCODE_S:						return KEY_S;
		case SDL_SCANCODE_D:						return KEY_D;
		case SDL_SCANCODE_F:						return KEY_F;
		case SDL_SCANCODE_G:						return KEY_G;
		case SDL_SCANCODE_H:						return KEY_H;
		case SDL_SCANCODE_J:						return KEY_J;
		case SDL_SCANCODE_K:						return KEY_K;
		case SDL_SCANCODE_L:						return KEY_L;
		case SDL_SCANCODE_SEMICOLON:		return KEY_SEMICOLON;
		case SDL_SCANCODE_APOSTROPHE:		return KEY_APOSTROPHE;
		case SDL_SCANCODE_GRAVE:				return KEY_TICK;
		case SDL_SCANCODE_LSHIFT:				return KEY_LSHIFT;
		case SDL_SCANCODE_BACKSLASH:		return KEY_BACKSLASH;
		case SDL_SCANCODE_Z:						return KEY_Z;
		case SDL_SCANCODE_X:						return KEY_X;
		case SDL_SCANCODE_C:						return KEY_C;
		case SDL_SCANCODE_V:						return KEY_V;
		case SDL_SCANCODE_B:						return KEY_B;
		case SDL_SCANCODE_N:						return KEY_N;
		case SDL_SCANCODE_M:						return KEY_M;
		case SDL_SCANCODE_COMMA:				return KEY_COMMA;
		case SDL_SCANCODE_PERIOD:				return KEY_PERIOD;
		case SDL_SCANCODE_SLASH:				return KEY_SLASH;
		case SDL_SCANCODE_RSHIFT:				return KEY_RSHIFT;
		case SDL_SCANCODE_KP_MULTIPLY:	return KEY_KPSTAR;
		case SDL_SCANCODE_LALT:					return KEY_LALT;
		case SDL_SCANCODE_SPACE:				return KEY_SPACE;
		case SDL_SCANCODE_CAPSLOCK:			return KEY_CAPS;
		case SDL_SCANCODE_F1:						return KEY_F1;
		case SDL_SCANCODE_F2:						return KEY_F2;
		case SDL_SCANCODE_F3:						return KEY_F3;
		case SDL_SCANCODE_F4:						return KEY_F4;
		case SDL_SCANCODE_F5:						return KEY_F5;
		case SDL_SCANCODE_F6:						return KEY_F6;
		case SDL_SCANCODE_F7:						return KEY_F7;
		case SDL_SCANCODE_F8:						return KEY_F8;
		case SDL_SCANCODE_F9:						return KEY_F9;
		case SDL_SCANCODE_F10:					return KEY_F10;
		case SDL_SCANCODE_NUMLOCKCLEAR:	return KEY_NUM;
		case SDL_SCANCODE_SCROLLLOCK:		return KEY_SCROLL;
		case SDL_SCANCODE_KP_7:					return KEY_KP7;
		case SDL_SCANCODE_KP_8:					return KEY_KP8;
		case SDL_SCANCODE_KP_9:					return KEY_KP9;
		case SDL_SCANCODE_KP_MINUS:			return KEY_KPMINUS;
		case SDL_SCANCODE_KP_4:					return KEY_KP4;
		case SDL_SCANCODE_KP_5:					return KEY_KP5;
		case SDL_SCANCODE_KP_6:					return KEY_KP6;
		case SDL_SCANCODE_KP_PLUS:			return KEY_KPPLUS;
		case SDL_SCANCODE_KP_1:					return KEY_KP1;
		case SDL_SCANCODE_KP_2:					return KEY_KP2;
		case SDL_SCANCODE_KP_3:					return KEY_KP3;
		case SDL_SCANCODE_KP_0:					return KEY_KP0;
		case SDL_SCANCODE_KP_PERIOD:		return KEY_KPDEL;
		case SDL_SCANCODE_NONUSBACKSLASH:	return KEY_102;
		case SDL_SCANCODE_F11:					return KEY_F11;
		case SDL_SCANCODE_F12:					return KEY_F12;
		case SDL_SCANCODE_INTERNATIONAL2:	return KEY_KANA;
		case SDL_SCANCODE_INTERNATIONAL4:	return KEY_CONVERT;
		case SDL_SCANCODE_INTERNATIONAL5:	return KEY_NOCONVERT;
		case SDL_SCANCODE_INTERNATIONAL3:	return KEY_YEN;
		case SDL_SCANCODE_KP_ENTER:			return KEY_KPENTER;
		case SDL_SCANCODE_RCTRL:				return KEY_RCTRL;
		case SDL_SCANCODE_KP_DIVIDE:		return KEY_KPSLASH;
		case SDL_SCANCODE_PRINTSCREEN:	return KEY_SYSREQ;
		case SDL_SCANCODE_RALT:					return KEY_RALT;
		case SDL_SCANCODE_HOME:					return KEY_HOME;
		case SDL_SCANCODE_UP:						return KEY_UP;
		case SDL_SCANCODE_PAGEUP:				return KEY_PGUP;
		case SDL_SCANCODE_LEFT:					return KEY_LEFT;
		case SDL_SCANCODE_RIGHT:				return KEY_RIGHT;
		case SDL_SCANCODE_END:					return KEY_END;
		case SDL_SCANCODE_DOWN:					return KEY_DOWN;
		case SDL_SCANCODE_PAGEDOWN:			return KEY_PGDN;
		case SDL_SCANCODE_INSERT:				return KEY_INS;
		case SDL_SCANCODE_DELETE:				return KEY_DEL;
		default:												return KEY_NONE;
	}
}

//-------------------------------------------------------------------------------------------------
/** Get a single keyboard event from the buffer */
//-------------------------------------------------------------------------------------------------
void SDL3Keyboard::getKey( KeyboardIO *key )
{
	DEBUG_ASSERTCRASH( key, ("SDL3Keyboard::getKey: no key") );
	key->sequence = 0;
	key->key = KEY_NONE;

	if( m_numKeys == 0 )
		return;

	*key = m_keyBuffer[ m_nextGetIndex ];
	m_nextGetIndex = ( m_nextGetIndex + 1 ) % KEYBOARD_BUFFER_SIZE;
	--m_numKeys;

	// set status as unused (unprocessed)
	key->status = KeyboardIO::STATUS_UNUSED;

}  // end getKey

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
SDL3Keyboard::SDL3Keyboard( void )
{
	memset( m_keyBuffer, 0, sizeof( m_keyBuffer ) );
	m_nextFreeIndex = 0;
	m_nextGetIndex = 0;
	m_numKeys = 0;
	m_sequence = 0;

	TheSDL3Keyboard = this;

}  // end SDL3Keyboard

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
SDL3Keyboard::~SDL3Keyboard( void )
{

	// remove our global reference that was for the event loop only
	TheSDL3Keyboard = NULL;

}  // end ~SDL3Keyboard

//-------------------------------------------------------------------------------------------------
/** initialize the keyboard */
//-------------------------------------------------------------------------------------------------
void SDL3Keyboard::init( void )
{

	// extending functionality
	Keyboard::init();

}  // end init

//-------------------------------------------------------------------------------------------------
/** Reset keyboard system */
//-------------------------------------------------------------------------------------------------
void SDL3Keyboard::reset( void )
{

	// extend functionality
	Keyboard::reset();

}  // end reset

//-------------------------------------------------------------------------------------------------
/** called once per frame to update the keyboard state */
//-------------------------------------------------------------------------------------------------
void SDL3Keyboard::update( void )
{

	// extending functionality
	Keyboard::update();

}  // end update

//-------------------------------------------------------------------------------------------------
/** Return TRUE if the caps lock key is down/hilighted */
//-------------------------------------------------------------------------------------------------
Bool SDL3Keyboard::getCapsState( void )
{
	return ( SDL_GetModState() & SDL_KMOD_CAPS ) ? TRUE : FALSE;
}  // end getCapsState

//-------------------------------------------------------------------------------------------------
/** Add an SDL keyboard event: keys to our buffer, typed text to the IME manager's window */
//-------------------------------------------------------------------------------------------------
void SDL3Keyboard::addSDLEvent( const SDL_Event *event )
{
	if( event->type == SDL_EVENT_TEXT_INPUT )
	{
		sendTextToIMEWindow( event->text.text );
		return;
	}

	if( event->type != SDL_EVENT_KEY_DOWN && event->type != SDL_EVENT_KEY_UP )
		return;

	// Enter types '\r' (WM_CHAR, repeated as the key), which ends the edit of a text entry
	if( event->type == SDL_EVENT_KEY_DOWN &&
			( event->key.scancode == SDL_SCANCODE_RETURN || event->key.scancode == SDL_SCANCODE_KP_ENTER ) )
		sendCharToIMEWindow( '\r' );

	// DirectInput doesn't repeat keys: Keyboard does
	if( event->key.repeat )
		return;

	UnsignedByte key = keyFromScancode( event->key.scancode );
	if( key == KEY_NONE )
		return;

	// a full buffer loses the key, as DirectInput's
	if( m_numKeys >= KEYBOARD_BUFFER_SIZE )
		return;

	KeyboardIO& io = m_keyBuffer[ m_nextFreeIndex ];
	io.key = key;
	io.status = KeyboardIO::STATUS_UNUSED;
	io.state = ( event->type == SDL_EVENT_KEY_DOWN ) ? KEY_STATE_DOWN : KEY_STATE_UP;
	io.sequence = ++m_sequence;

	m_nextFreeIndex = ( m_nextFreeIndex + 1 ) % KEYBOARD_BUFFER_SIZE;
	++m_numKeys;

}  // end addSDLEvent
