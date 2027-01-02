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

// FILE: EntEnraged.cpp ///////////////////////////////////////////////////////////////////////////
// Desc:   Makes an ent angry when others die
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "EntEnraged.h"

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
EntEnragedUpdateModuleData::EntEnragedUpdateModuleData()
{
	m_scanDelayTime = LOGICFRAMES_PER_SECOND;
	m_enragedTime = 0;
	m_timeUntilCanRageAgain = 0;
	m_scanDistance = 300.0f;
	m_enragedTransitionTime = 0;
	m_enragedTransitionFX = NULL;
	m_enragedOnBuffFX = NULL;
	m_enragedOffBuffFX = NULL;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void EntEnragedUpdateModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	UpdateModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "ScanDelayTime", INI::parseDurationUnsignedInt, NULL, offsetof( EntEnragedUpdateModuleData, m_scanDelayTime ) },
		{ "EnragedTime", INI::parseDurationUnsignedInt, NULL, offsetof( EntEnragedUpdateModuleData, m_enragedTime ) },
		{ "TimeUntilCanRageAgain", INI::parseDurationUnsignedInt, NULL, offsetof( EntEnragedUpdateModuleData, m_timeUntilCanRageAgain ) },
		{ "ScanDistance", INI::parseReal, NULL, offsetof( EntEnragedUpdateModuleData, m_scanDistance ) },
		{ "HatedObjectFilter", INI::parseAsciiStringVector, NULL, offsetof( EntEnragedUpdateModuleData, m_hatedObjectFilter ) },
		{ "FriendlyDeadFilter", INI::parseAsciiStringVector, NULL, offsetof( EntEnragedUpdateModuleData, m_friendlyDeadFilter ) },
		{ "EnragedTransitionTime", INI::parseDurationUnsignedInt, NULL, offsetof( EntEnragedUpdateModuleData, m_enragedTransitionTime ) },
		{ "EnragedTransitionFX", INI::parseFXList, NULL, offsetof( EntEnragedUpdateModuleData, m_enragedTransitionFX ) },
		{ "EnragedOnBuffFX", INI::parseFXList, NULL, offsetof( EntEnragedUpdateModuleData, m_enragedOnBuffFX ) },
		{ "EnragedOffBuffFX", INI::parseFXList, NULL, offsetof( EntEnragedUpdateModuleData, m_enragedOffBuffFX ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
EntEnragedUpdate::EntEnragedUpdate( Thing *thing, const ModuleData* moduleData ) :
	UpdateModule( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
EntEnragedUpdate::~EntEnragedUpdate( void )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
UpdateSleepTime EntEnragedUpdate::update()
{
	return UPDATE_SLEEP_FOREVER;
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void EntEnragedUpdate::crc( Xfer *xfer )
{
	UpdateModule::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void EntEnragedUpdate::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	UpdateModule::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void EntEnragedUpdate::loadPostProcess( void )
{
	UpdateModule::loadPostProcess();
}
