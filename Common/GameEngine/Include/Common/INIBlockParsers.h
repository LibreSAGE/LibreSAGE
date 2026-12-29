/*
**	Command & Conquer Generals(tm)
**	Command & Conquer Generals Zero Hour(tm)
**	The Battle for Middle-earth(tm)
**	Copyright 2025 Electronic Arts Inc.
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

// FILE: INIBlockParsers.h ////////////////////////////////////////////////////////////////////////
// Desc:   The blocks INI files can contain. The INI reader does not know them itself; every program
//         registers them before it loads its first INI file.
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef __INIBLOCKPARSERS_H_
#define __INIBLOCKPARSERS_H_

#include "Common/INI.h"

struct BlockParse
{
	BlockParse *next;					///< used by the INI reader; first, as in BFME
	const char *token;					///< the word that starts the block, unique
	INIBlockParse parse;
};

/// Adds an array of blocks that ends with a NULL token. It is not copied and must stay valid.
extern void registerBlockParses( BlockParse *parsers );

/// How lines are passed on, which decides the checksum of the INI files. Set for Generals.
extern Bool theINILinesEndWithSpace;

/// Adds the blocks of the game and sets the options of the reader for it.
extern void registerINIBlockParsers( void );

#endif // __INIBLOCKPARSERS_H_
