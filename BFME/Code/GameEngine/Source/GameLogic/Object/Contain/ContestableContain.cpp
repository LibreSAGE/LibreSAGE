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

// FILE: ContestableContain.cpp ///////////////////////////////////////////////////////////////////
// Desc:   A building that the enemy has to fight for
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "ContestableContain.h"

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
ContestableContainModuleData::ContestableContainModuleData()
{
	m_maxAttackersPerTarget = 4;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void ContestableContainModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	HordeGarrisonContainModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "MaxAttackersPerTarget", INI::parseUnsignedByte, NULL, offsetof( ContestableContainModuleData, m_maxAttackersPerTarget ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
ContestableContain::ContestableContain( Thing *thing, const ModuleData* moduleData ) :
	HordeGarrisonContain( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
ContestableContain::~ContestableContain( void )
{
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void ContestableContain::crc( Xfer *xfer )
{
	HordeGarrisonContain::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void ContestableContain::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	HordeGarrisonContain::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void ContestableContain::loadPostProcess( void )
{
	HordeGarrisonContain::loadPostProcess();
}
