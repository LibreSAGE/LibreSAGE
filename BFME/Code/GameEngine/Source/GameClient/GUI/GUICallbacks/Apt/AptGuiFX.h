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

// FILE: AptGuiFX.h ///////////////////////////////////////////////////////////////////////////////
// Desc:   The movie in front of all others: tooltips, and the end of a game
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _APTGUIFX_H_
#define _APTGUIFX_H_

#include "Lib/BaseType.h"
#include "GameClient/Color.h"

class AsciiString;
class UnicodeString;

//-------------------------------------------------------------------------------------------------
/** The movie GuiFX.apt. It is there all the time, in the highest level. AptMessageBox uses it, too. The
	* names of the functions from ShowToolTip on are those in the movie, the others are guessed.
	*
	* @todo Nothing uses it yet: the tooltips are still those of Mouse::drawTooltip(), and the end of a
	* game is not shown. Its pictures are models (SFE_GoodVW, SFE_EvilVW), which nothing draws yet. */
//-------------------------------------------------------------------------------------------------
namespace AptGuiFX
{
	void init( void );			///< needs TheAptPlayer
	void shutdown( void );
	Int getLevel( void );		///< AptPlayer::NO_LEVEL if the movie cannot be called (yet)

	/// The box gets the size of the text. Call MoveToolTip() afterwards.
	void ShowToolTip( const UnicodeString& text, const AsciiString& font, Int pointSize, Bool bold, Color color );
	void HideToolTip( void );
	void MoveToolTip( Int x, Int y );	///< the position of the mouse in pixels; the box stays in the display

	/// The picture for a victory or a defeat; isGood is the side. The sounds can be empty.
	void ShowEndGame( Bool isGood, const AsciiString& sound1, const AsciiString& sound2 );
	void HideEndGame( void );
}

#endif // _APTGUIFX_H_
