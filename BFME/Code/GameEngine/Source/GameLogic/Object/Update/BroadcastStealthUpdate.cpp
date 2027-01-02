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

// FILE: BroadcastStealthUpdate.cpp ///////////////////////////////////////////////////////////////
// Desc:   Hides the objects around an object
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "BroadcastStealthUpdate.h"

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
BroadcastStealthUpdateModuleData::BroadcastStealthUpdateModuleData()
{
	m_radius = 100.0f;
	m_delayBetweenUpdates = 0;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void BroadcastStealthUpdateModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	UpdateModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "AllowKindOf", KindOfMaskType::parseFromINI, NULL, offsetof( BroadcastStealthUpdateModuleData, m_allowKindOf ) },
		{ "Radius", INI::parseReal, NULL, offsetof( BroadcastStealthUpdateModuleData, m_radius ) },
		{ "DelayBetweenUpdates", INI::parseInt, NULL, offsetof( BroadcastStealthUpdateModuleData, m_delayBetweenUpdates ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
	p.add( UpgradeMuxData::getFieldParse(), offsetof( BroadcastStealthUpdateModuleData, m_upgradeMuxData ) );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
BroadcastStealthUpdate::BroadcastStealthUpdate( Thing *thing, const ModuleData* moduleData ) :
	UpdateModule( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
BroadcastStealthUpdate::~BroadcastStealthUpdate( void )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
UpdateSleepTime BroadcastStealthUpdate::update()
{
	return UPDATE_SLEEP_FOREVER;
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void BroadcastStealthUpdate::crc( Xfer *xfer )
{
	UpdateModule::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void BroadcastStealthUpdate::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	UpdateModule::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void BroadcastStealthUpdate::loadPostProcess( void )
{
	UpdateModule::loadPostProcess();
}
