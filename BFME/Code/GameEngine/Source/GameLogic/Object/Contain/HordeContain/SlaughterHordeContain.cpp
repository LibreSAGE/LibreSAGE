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

// FILE: SlaughterHordeContain.cpp ////////////////////////////////////////////////////////////////
// Desc:   A building that turns the units that enter into resources
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "SlaughterHordeContain.h"

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
SlaughterHordeContainModuleData::SlaughterHordeContainModuleData()
{
	m_cashBackPercent = 0.5f;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void SlaughterHordeContainModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	HordeGarrisonContainModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "CashBackPercent", INI::parsePercentToReal, NULL, offsetof( SlaughterHordeContainModuleData, m_cashBackPercent ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
SlaughterHordeContain::SlaughterHordeContain( Thing *thing, const ModuleData* moduleData ) :
	HordeGarrisonContain( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
SlaughterHordeContain::~SlaughterHordeContain( void )
{
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void SlaughterHordeContain::crc( Xfer *xfer )
{
	HordeGarrisonContain::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void SlaughterHordeContain::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	HordeGarrisonContain::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void SlaughterHordeContain::loadPostProcess( void )
{
	HordeGarrisonContain::loadPostProcess();
}
