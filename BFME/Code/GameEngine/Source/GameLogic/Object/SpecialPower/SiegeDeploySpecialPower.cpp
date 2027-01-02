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

// FILE: SiegeDeploySpecialPower.cpp //////////////////////////////////////////////////////////////
// Desc:   Puts a siege tower or a ladder against a wall
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "SiegeDeploySpecialPower.h"

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
SiegeDeploySpecialPowerModuleData::SiegeDeploySpecialPowerModuleData()
{
	m_lowerDelay = 0;
	m_raiseDelay = 0;
	m_evacuatePassengersOnDeploy = TRUE;
	m_evacuateCrewOnDeploy = FALSE;
	m_skipAdjustPosition = FALSE;
	m_wallSearchDistance = 500.0f;
	m_awayFromWallWaitDist = 200.0f;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void SiegeDeploySpecialPowerModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	SpecialPowerUpdateModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "LowerDelay", INI::parseDurationUnsignedInt, NULL, offsetof( SiegeDeploySpecialPowerModuleData, m_lowerDelay ) },
		{ "RaiseDelay", INI::parseDurationUnsignedInt, NULL, offsetof( SiegeDeploySpecialPowerModuleData, m_raiseDelay ) },
		{ "EvacuatePassengersOnDeploy", INI::parseBool, NULL, offsetof( SiegeDeploySpecialPowerModuleData, m_evacuatePassengersOnDeploy ) },
		{ "EvacuateCrewOnDeploy", INI::parseBool, NULL, offsetof( SiegeDeploySpecialPowerModuleData, m_evacuateCrewOnDeploy ) },
		{ "SkipAdjustPosition", INI::parseBool, NULL, offsetof( SiegeDeploySpecialPowerModuleData, m_skipAdjustPosition ) },
		{ "WallSearchDistance", INI::parseReal, NULL, offsetof( SiegeDeploySpecialPowerModuleData, m_wallSearchDistance ) },
		{ "AwayFromWallWaitDist", INI::parseReal, NULL, offsetof( SiegeDeploySpecialPowerModuleData, m_awayFromWallWaitDist ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
SiegeDeploySpecialPower::SiegeDeploySpecialPower( Thing *thing, const ModuleData* moduleData ) :
	UpdateModule( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
SiegeDeploySpecialPower::~SiegeDeploySpecialPower( void )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
UpdateSleepTime SiegeDeploySpecialPower::update()
{
	return UPDATE_SLEEP_FOREVER;
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void SiegeDeploySpecialPower::crc( Xfer *xfer )
{
	UpdateModule::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void SiegeDeploySpecialPower::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	UpdateModule::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void SiegeDeploySpecialPower::loadPostProcess( void )
{
	UpdateModule::loadPostProcess();
}
