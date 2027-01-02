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

// FILE: AptMessageBox.cpp ////////////////////////////////////////////////////////////////////////
// Desc:   A question or a message in front of all screens
//
// The states, the types, the commands, and when the box is large are those of the original.
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine

#include "GameClient/GUI/AptPlayer.h"
#include "GameClient/GUI/GUICallbacks/Apt/AptGuiFX.h"
#include "GameClient/GUI/GUICallbacks/Apt/AptMessageBox.h"

///////////////////////////////////////////////////////////////////////////////////////////////////
// PRIVATE DATA ///////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

AptMessageBox *AptMessageBox::s_instance = NULL;

/// The movie has a larger box for longer texts
static const Int MAX_SMALL_LENGTH = 256;

static const char *const TITLE_TEXT = "APT:MessageBoxGenericTitle";
static const char *const BODY_TEXT = "APT:MessageBoxGenericText";

/// The names of the types in the movie
static const char *const s_typeNames[ AptMessageBox::MBT_NUMOF ] = { "Ok", "OkCancel", "YesNo", "NonInteractive" };

///////////////////////////////////////////////////////////////////////////////////////////////////
// PRIVATE FUNCTIONS //////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

//-------------------------------------------------------------------------------------------------
/** The original also registers MessageBoxShowing, MessageBoxShown, MessageBoxHiding and
	* MessageBoxHidden, for a second callback. @todo add it when a screen needs it */
//-------------------------------------------------------------------------------------------------
AptMessageBox::AptMessageBox( void ) :
	m_state( STATE_NONE ),
	m_messageBoxType( MBT_NUMOF ),
	m_hasTimeout( FALSE ),
	m_hideTime( 0 ),
	m_isLarge( FALSE ),
	m_hideNow( FALSE )
{
	DEBUG_ASSERTCRASH( s_instance == NULL, ("Should only be one!\n") );
	s_instance = this;

	TheAptPlayer->AddCommand( "AptGuiFX::MessageBoxOk", [this]( const AsciiString& ) { onButton( BUTTON_OK ); } );
	TheAptPlayer->AddCommand( "AptGuiFX::MessageBoxCancel", [this]( const AsciiString& ) { onButton( BUTTON_CANCEL ); } );
	TheAptPlayer->AddCommand( "AptGuiFX::MessageBoxYes", [this]( const AsciiString& ) { onButton( BUTTON_YES ); } );
	TheAptPlayer->AddCommand( "AptGuiFX::MessageBoxNo", [this]( const AsciiString& ) { onButton( BUTTON_NO ); } );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
AptMessageBox::~AptMessageBox( void )
{
	s_instance = NULL;
	if( TheAptPlayer == NULL )
		return;

	TheAptPlayer->RemoveCommand( "AptGuiFX::MessageBoxOk" );
	TheAptPlayer->RemoveCommand( "AptGuiFX::MessageBoxCancel" );
	TheAptPlayer->RemoveCommand( "AptGuiFX::MessageBoxYes" );
	TheAptPlayer->RemoveCommand( "AptGuiFX::MessageBoxNo" );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void AptMessageBox::setContent( MessageBoxType type, const UnicodeString& title, const UnicodeString& text, const ButtonFunc& func )
{
	DEBUG_ASSERTCRASH( type >= 0 && type < MBT_NUMOF, ("messageBoxType >= 0 && messageBoxType < MBT_NUMOF\n") );
	m_messageBoxType = type;
	m_func = func;
	m_hasTimeout = FALSE;
	m_hideNow = FALSE;
	m_isLarge = text.getLength() > MAX_SMALL_LENGTH;

	AptDefineString( TITLE_TEXT, title.isEmpty() ? UnicodeString( L" " ) : title );
	AptDefineString( BODY_TEXT, text );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void AptMessageBox::updateState( void )
{
	if( m_state == STATE_SHOW || m_state == STATE_HIDE || m_state == STATE_CHANGE )
	{
		Int level = AptGuiFX::getLevel();
		if( level == AptPlayer::NO_LEVEL )
			return;

		std::vector<AsciiString> params;
		if( m_state == STATE_HIDE )
		{
			params.push_back( m_hideNow ? "1" : "0" );
			TheAptPlayer->CallFunction( level, "HideMessageBox", params );
			m_state = STATE_NONE;
			m_hideNow = FALSE;
		}
		else
		{
			params.push_back( s_typeNames[ m_messageBoxType ] );
			if( m_state == STATE_SHOW )
				params.push_back( m_isLarge ? "1" : "0" );
			TheAptPlayer->CallFunction( level, m_state == STATE_SHOW ? "ShowMessageBox" : "ChangeMessageBox", params );
			m_state = STATE_VISIBLE;
		}
	}

	if( m_state == STATE_VISIBLE && m_hasTimeout && (Int)(timeGetTime() - m_hideTime) >= 0 )
		Hide();
}

//-------------------------------------------------------------------------------------------------
/** The movie closes the box itself */
//-------------------------------------------------------------------------------------------------
void AptMessageBox::onButton( Button button )
{
	// A second click while it closes
	if( m_messageBoxType == MBT_NUMOF )
		return;

	m_messageBoxType = MBT_NUMOF;
	m_state = STATE_NONE;
	m_hasTimeout = FALSE;

	// The function can show the next one.
	ButtonFunc func = m_func;
	m_func = ButtonFunc();
	if( func )
		func( button );
}

///////////////////////////////////////////////////////////////////////////////////////////////////
// PUBLIC FUNCTIONS ///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void AptMessageBox::init( void )
{
	if( s_instance == NULL && TheAptPlayer )
		new AptMessageBox;	// sets s_instance
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void AptMessageBox::shutdown( void )
{
	delete s_instance;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void AptMessageBox::update( void )
{
	if( s_instance )
		s_instance->updateState();
}

//-------------------------------------------------------------------------------------------------
/** The movie is told in the next update, and not in the command of a button, which still closes the last
	* box after it */
//-------------------------------------------------------------------------------------------------
void AptMessageBox::Show( MessageBoxType type, const UnicodeString& title, const UnicodeString& text,
													const ButtonFunc& func, UnsignedInt timeout )
{
	DEBUG_ASSERTCRASH( Instance(), ("Message box class not initialized.\n") );
	if( Instance() == NULL )
		return;

	DEBUG_ASSERTCRASH( s_instance->m_messageBoxType == MBT_NUMOF, ("Multiple message boxes at the same time are not allowed.\n") );
	s_instance->setContent( type, title, text, func );
	s_instance->m_hasTimeout = timeout > 0;
	s_instance->m_hideTime = timeGetTime() + timeout;
	s_instance->m_state = STATE_SHOW;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void AptMessageBox::Change( MessageBoxType type, const UnicodeString& title, const UnicodeString& text, const ButtonFunc& func )
{
	DEBUG_ASSERTCRASH( Instance(), ("Message box class not initialized.\n") );
	if( Instance() == NULL )
		return;

	// If the movie does not show one yet, it still has to.
	s_instance->setContent( type, title, text, func );
	s_instance->m_state = s_instance->m_state == STATE_VISIBLE || s_instance->m_state == STATE_CHANGE ? STATE_CHANGE : STATE_SHOW;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void AptMessageBox::Hide( Bool now )
{
	DEBUG_ASSERTCRASH( Instance(), ("Message box class not initialized.\n") );
	if( !isVisible() )
		return;

	s_instance->m_messageBoxType = MBT_NUMOF;
	s_instance->m_func = ButtonFunc();
	s_instance->m_hasTimeout = FALSE;
	s_instance->m_hideNow = now;
	// If the movie does not know of it yet, it does not have to.
	s_instance->m_state = s_instance->m_state == STATE_SHOW ? STATE_NONE : STATE_HIDE;
}
