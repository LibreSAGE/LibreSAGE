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

// FILE: LargeGroupAudioUpdate.cpp ////////////////////////////////////////////////////////////////
// Desc:   Plays the sounds of a large group of units instead of those of each unit
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "LargeGroupAudioUpdate.h"

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
LargeGroupAudioUpdateModuleData::LargeGroupAudioUpdateModuleData()
{
	m_timeBetweenUpdatesMin = 0;
	m_timeBetweenUpdatesVariation = 1;
	m_unitWeight = 1;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void LargeGroupAudioUpdateModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	UpdateModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "TimeBetweenUpdatesMin", INI::parseDurationUnsignedInt, NULL, offsetof( LargeGroupAudioUpdateModuleData, m_timeBetweenUpdatesMin ) },
		{ "TimeBetweenUpdatesVariation", INI::parseDurationUnsignedInt, NULL, offsetof( LargeGroupAudioUpdateModuleData, m_timeBetweenUpdatesVariation ) },
		{ "UnitWeight", INI::parseUnsignedShort, NULL, offsetof( LargeGroupAudioUpdateModuleData, m_unitWeight ) },
		{ "Key", INI::parseAsciiStringVectorAppend, NULL, offsetof( LargeGroupAudioUpdateModuleData, m_keys ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
LargeGroupAudioUpdate::LargeGroupAudioUpdate( Thing *thing, const ModuleData* moduleData ) :
	UpdateModule( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
LargeGroupAudioUpdate::~LargeGroupAudioUpdate( void )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
UpdateSleepTime LargeGroupAudioUpdate::update()
{
	return UPDATE_SLEEP_FOREVER;
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void LargeGroupAudioUpdate::crc( Xfer *xfer )
{
	UpdateModule::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void LargeGroupAudioUpdate::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	UpdateModule::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void LargeGroupAudioUpdate::loadPostProcess( void )
{
	UpdateModule::loadPostProcess();
}
