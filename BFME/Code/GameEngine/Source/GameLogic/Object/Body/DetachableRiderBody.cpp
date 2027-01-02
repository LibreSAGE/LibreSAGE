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

// FILE: DetachableRiderBody.cpp //////////////////////////////////////////////////////////////////
// Desc:   The body of a horse, which can live on without its rider
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "DetachableRiderBody.h"

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
DetachableRiderBodyModuleData::DetachableRiderBodyModuleData()
{
	m_healthPercentWhenRiderDies = 1.0f;
	m_startsActive = FALSE;
	m_riderlessDeathChance = 0.0f;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void DetachableRiderBodyModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	ActiveBodyModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "HealthPercentageWhenRiderDies", INI::parsePercentToReal, NULL, offsetof( DetachableRiderBodyModuleData, m_healthPercentWhenRiderDies ) },
		{ "StartsActive", INI::parseBool, NULL, offsetof( DetachableRiderBodyModuleData, m_startsActive ) },
		{ "RiderlessDeathChance", INI::parsePercentToReal, NULL, offsetof( DetachableRiderBodyModuleData, m_riderlessDeathChance ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
	p.add( UpgradeMuxData::getFieldParse(), offsetof( DetachableRiderBodyModuleData, m_upgradeMuxData ) );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
DetachableRiderBody::DetachableRiderBody( Thing *thing, const ModuleData* moduleData ) :
	ActiveBody( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
DetachableRiderBody::~DetachableRiderBody( void )
{
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void DetachableRiderBody::crc( Xfer *xfer )
{
	ActiveBody::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void DetachableRiderBody::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	ActiveBody::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void DetachableRiderBody::loadPostProcess( void )
{
	ActiveBody::loadPostProcess();
}
