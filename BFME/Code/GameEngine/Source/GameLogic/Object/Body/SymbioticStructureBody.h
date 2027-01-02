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

// FILE: SymbioticStructureBody.h /////////////////////////////////////////////////////////////////
// Desc:   The body of a structure that belongs to another one, such as a part of a keep
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _SYMBIOTICSTRUCTUREBODY_H_
#define _SYMBIOTICSTRUCTUREBODY_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "GameLogic/Module/ActiveBody.h"

// The names of the members are guessed.

//-------------------------------------------------------------------------------------------------
class SymbioticStructuresBodyModuleData : public ActiveBodyModuleData
{
public:
	AsciiString m_symbioteName;

	SymbioticStructuresBodyModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: it has its own health */
//-------------------------------------------------------------------------------------------------
class SymbioticStructuresBody : public ActiveBody
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( SymbioticStructuresBody, "SymbioticStructuresBody" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( SymbioticStructuresBody, SymbioticStructuresBodyModuleData )

public:

	SymbioticStructuresBody( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration
};

#endif // _SYMBIOTICSTRUCTUREBODY_H_
