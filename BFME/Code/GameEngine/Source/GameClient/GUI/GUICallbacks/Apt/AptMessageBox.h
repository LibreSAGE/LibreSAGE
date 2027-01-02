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

// FILE: AptMessageBox.h //////////////////////////////////////////////////////////////////////////
// Desc:   A question or a message in front of all screens
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _APTMESSAGEBOX_H_
#define _APTMESSAGEBOX_H_

#include <functional>

#include "Common/UnicodeString.h"

//-------------------------------------------------------------------------------------------------
/** The message box of the movie GuiFX.apt (AptGuiFX has to be there). There is only one at a time.
	*
	* Instance, s_instance, m_messageBoxType, MBT_NUMOF and the commands are names of the original. The
	* order of the types is its order, too. The other names are guessed.
	*
	* @todo Nothing uses it yet: MessageBoxOk() and the others of MessageBox.h are still windows. */
//-------------------------------------------------------------------------------------------------
class AptMessageBox
{
public:
	enum MessageBoxType
	{
		MBT_OK,
		MBT_OK_CANCEL,
		MBT_YES_NO,
		MBT_NON_INTERACTIVE,	///< without buttons, until Hide()

		MBT_NUMOF							///< there is no message box
	};

	enum Button
	{
		BUTTON_OK,
		BUTTON_CANCEL,
		BUTTON_YES,
		BUTTON_NO
	};

	/// The box closes itself. Another one can be shown at once.
	typedef std::function<void( Button button )> ButtonFunc;

	static void init( void );
	static void shutdown( void );
	static void update( void );		///< AptPlayer calls it
	static AptMessageBox *Instance( void ) { return s_instance; }

	/// timeout: closes it after so many milliseconds without calling the function. 0: never
	static void Show( MessageBoxType type, const UnicodeString& title, const UnicodeString& text,
										const ButtonFunc& func = ButtonFunc(), UnsignedInt timeout = 0 );
	/// Replaces what is shown, without the animation
	static void Change( MessageBoxType type, const UnicodeString& title, const UnicodeString& text,
											const ButtonFunc& func = ButtonFunc() );
	static void Hide( Bool now = FALSE );	///< now: without the animation
	static Bool isVisible( void ) { return s_instance && s_instance->m_messageBoxType != MBT_NUMOF; }

private:
	/// What the movie has to be told, as soon as it is loaded
	enum State
	{
		STATE_NONE,
		STATE_VISIBLE,
		STATE_SHOW,
		STATE_HIDE,
		STATE_CHANGE
	};

	AptMessageBox( void );
	~AptMessageBox( void );

	void setContent( MessageBoxType type, const UnicodeString& title, const UnicodeString& text, const ButtonFunc& func );
	void updateState( void );
	void onButton( Button button );

	static AptMessageBox *s_instance;

	State m_state;
	MessageBoxType m_messageBoxType;
	ButtonFunc m_func;
	Bool m_hasTimeout;
	UnsignedInt m_hideTime;
	Bool m_isLarge;
	Bool m_hideNow;
};

#endif // _APTMESSAGEBOX_H_
