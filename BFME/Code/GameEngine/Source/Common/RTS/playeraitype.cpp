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

// FILE: playeraitype.cpp /////////////////////////////////////////////////////////////////////////
// Desc:   The kinds of computer players: PlayerAITypes.ini
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine

#include "playeraitype.h"

#include <ini/INI.h>

PlayerAITypeSet *ThePlayerAITypeSet = NULL;

static const FieldParse thePlayerAITypeFieldParseTable[] =
{
	{ "LibraryMap",	INI::parseQuotedAsciiString,	NULL, offsetof( PlayerAIType, m_libraryMap ) },
	{ NULL,	NULL,	NULL, 0 }
};

static BlockParse thePlayerAITypeBlocks[] =
{
	{ NULL, "PlayerAIType",	PlayerAITypeSet::parsePlayerAIType },
	{ NULL, NULL, NULL }
};

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void PlayerAITypeSet::init( void )
{
	registerBlockParses( thePlayerAITypeBlocks );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
const PlayerAIType *PlayerAITypeSet::findPlayerAIType( const AsciiString& name ) const
{
	PlayerAITypeMap::const_iterator it = m_types.find( name );
	return it != m_types.end() ? &it->second : NULL;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
/*static*/ void PlayerAITypeSet::parsePlayerAIType( INI *ini )
{
	AsciiString name( ini->getNextToken() );
	ini->initFromINI( &ThePlayerAITypeSet->m_types[name], thePlayerAITypeFieldParseTable );
}
