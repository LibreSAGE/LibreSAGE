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

// FILE: SymbioticStructureBody.cpp ///////////////////////////////////////////////////////////////
// Desc:   The body of a structure that belongs to another one, such as a part of a keep
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "SymbioticStructureBody.h"

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
SymbioticStructuresBodyModuleData::SymbioticStructuresBodyModuleData()
{
	m_symbioteName = "Not likely to duplicate this name, is he, Fred?";	// the default of the original
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void SymbioticStructuresBodyModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	ActiveBodyModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "Symbiote", INI::parseAsciiString, NULL, offsetof( SymbioticStructuresBodyModuleData, m_symbioteName ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
SymbioticStructuresBody::SymbioticStructuresBody( Thing *thing, const ModuleData* moduleData ) :
	ActiveBody( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
SymbioticStructuresBody::~SymbioticStructuresBody( void )
{
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void SymbioticStructuresBody::crc( Xfer *xfer )
{
	ActiveBody::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void SymbioticStructuresBody::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	ActiveBody::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void SymbioticStructuresBody::loadPostProcess( void )
{
	ActiveBody::loadPostProcess();
}
