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

// IMEManagerUnix.cpp /////////////////////////////////////////////////////////
// The input method editor (IMEManager.h) on Unix. IMEManager.cpp talks to the IME of Windows;
// here the desktop's input method shows its own windows, so the manager has nothing to do but
// remember the window it is attached to.
///////////////////////////////////////////////////////////////////////////////

#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine

#include "GameClient/IMEManager.h"

class IMEManager : public IMEManagerInterface
{
	public:
		IMEManager() : m_window(NULL), m_enabled(TRUE) { }

		virtual void init( void ) { }
		virtual void reset( void ) { }
		virtual void update( void ) { }

		virtual void attach( GameWindow *window ) { m_window = window; }
		virtual void detatch( void ) { m_window = NULL; }
		virtual void enable( void ) { m_enabled = TRUE; }
		virtual void disable( void ) { m_enabled = FALSE; }
		virtual Bool isEnabled( void ) { return m_enabled; }
		virtual Bool isAttachedTo( GameWindow *window ) { return m_window == window; }
		virtual GameWindow *getWindow( void ) { return m_window; }
		virtual Bool isComposing( void ) { return FALSE; }
		virtual void getCompositionString( UnicodeString &string ) { string.clear(); }
		virtual Int getCompositionCursorPosition( void ) { return 0; }
		virtual Int getIndexBase( void ) { return 1; }

		virtual Int getCandidateCount() { return 0; }
		virtual UnicodeString *getCandidate( Int index ) { return NULL; }
		virtual Int getSelectedCandidateIndex() { return 0; }
		virtual Int getCandidatePageSize() { return 0; }
		virtual Int getCandidatePageStart() { return 0; }

		virtual Bool serviceIMEMessage( void *windowsHandle, UnsignedInt message, Int wParam, Int lParam ) { return FALSE; }
		virtual Int result( void ) { return 0; }

	private:
		GameWindow *m_window;
		Bool m_enabled;
};

IMEManagerInterface *TheIMEManager = NULL;

IMEManagerInterface *CreateIMEManagerInterface( void )
{
	return NEW IMEManager;
}
