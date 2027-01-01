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

// FILE: playeraitype.h ///////////////////////////////////////////////////////////////////////////
// Desc:   The kinds of computer players: PlayerAITypes.ini
//
// The names of the files, the block, its field and ThePlayerAITypeSet are those of the original.
// The names of the classes and of their members are not known.
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef __PLAYERAITYPE_H_
#define __PLAYERAITYPE_H_

#include <map>

#include "Common/AsciiString.h"
#include <subsystem/SubsystemInterface.h>

class INI;

/// A kind of computer player
struct PlayerAIType
{
	AsciiString m_libraryMap;		///< the map with its scripts
};

class PlayerAITypeSet : public SubsystemInterface
{
public:
	virtual void init( void );
	virtual void reset( void ) { }
	virtual void update( void ) { }

	const PlayerAIType *findPlayerAIType( const AsciiString& name ) const;		///< NULL if there is none

	static void parsePlayerAIType( INI *ini );

private:
	typedef std::map<AsciiString, PlayerAIType> PlayerAITypeMap;
	PlayerAITypeMap m_types;
};

extern PlayerAITypeSet *ThePlayerAITypeSet;

#endif // __PLAYERAITYPE_H_
