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

// FILE: MonsterDockUpdate.cpp ////////////////////////////////////////////////////////////////////
// Desc:   Presumably lets monsters dock at a building
//         The name of the module comes from the original, that of this file is guessed.
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "MonsterDockUpdate.h"

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
MonsterDockUpdateModuleData::MonsterDockUpdateModuleData()
{
	m_dockedAnimationTime = 0;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void MonsterDockUpdateModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	DockUpdateModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "DockableObjectFilter", INI::parseAsciiStringVector, NULL, offsetof( MonsterDockUpdateModuleData, m_dockableObjectFilter ) },
		{ "DockedAnimationTime", INI::parseDurationUnsignedInt, NULL, offsetof( MonsterDockUpdateModuleData, m_dockedAnimationTime ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
MonsterDockUpdate::MonsterDockUpdate( Thing *thing, const ModuleData* moduleData ) :
	DockUpdate( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
MonsterDockUpdate::~MonsterDockUpdate( void )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
Bool MonsterDockUpdate::action( Object* /*docker*/, Object * /*drone*/ )
{
	return FALSE;
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void MonsterDockUpdate::crc( Xfer *xfer )
{
	DockUpdate::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void MonsterDockUpdate::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	DockUpdate::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void MonsterDockUpdate::loadPostProcess( void )
{
	DockUpdate::loadPostProcess();
}
