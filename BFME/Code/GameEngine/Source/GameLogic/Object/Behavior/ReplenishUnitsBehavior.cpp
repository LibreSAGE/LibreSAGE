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

// FILE: ReplenishUnitsBehavior.cpp ///////////////////////////////////////////////////////////////
// Desc:   Brings new members to the hordes nearby
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "ReplenishUnitsBehavior.h"

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
ReplenishUnitsBehaviorModuleData::ReplenishUnitsBehaviorModuleData()
{
	m_startsActive = FALSE;
	m_replenishDelay = LOGICFRAMES_PER_SECOND;
	m_replenishRadius = 100.0f;
	m_noReplenishIfEnemyWithinRadius = 0.0f;
	m_replenishFXList = NULL;
	m_replenishHordeMembersOnly = FALSE;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void ReplenishUnitsBehaviorModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	UpdateModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "StartsActive", INI::parseBool, NULL, offsetof( ReplenishUnitsBehaviorModuleData, m_startsActive ) },
		{ "ReplenishDelay", INI::parseDurationUnsignedInt, NULL, offsetof( ReplenishUnitsBehaviorModuleData, m_replenishDelay ) },
		{ "ReplenishRadius", INI::parseReal, NULL, offsetof( ReplenishUnitsBehaviorModuleData, m_replenishRadius ) },
		{ "NoReplenishIfEnemyWithinRadius", INI::parseReal, NULL, offsetof( ReplenishUnitsBehaviorModuleData, m_noReplenishIfEnemyWithinRadius ) },
		{ "ReplenishFXList", INI::parseFXList, NULL, offsetof( ReplenishUnitsBehaviorModuleData, m_replenishFXList ) },
		{ "ReplenishStatii", ObjectStatusMaskType::parseFromINI, NULL, offsetof( ReplenishUnitsBehaviorModuleData, m_replenishStatii ) },
		{ "ReplenishHordeMembersOnly", INI::parseBool, NULL, offsetof( ReplenishUnitsBehaviorModuleData, m_replenishHordeMembersOnly ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
	p.add( UpgradeMuxData::getFieldParse(), offsetof( ReplenishUnitsBehaviorModuleData, m_upgradeMuxData ) );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
ReplenishUnitsBehavior::ReplenishUnitsBehavior( Thing *thing, const ModuleData* moduleData ) :
	UpdateModule( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
ReplenishUnitsBehavior::~ReplenishUnitsBehavior( void )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
UpdateSleepTime ReplenishUnitsBehavior::update()
{
	return UPDATE_SLEEP_FOREVER;
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void ReplenishUnitsBehavior::crc( Xfer *xfer )
{
	UpdateModule::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void ReplenishUnitsBehavior::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	UpdateModule::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void ReplenishUnitsBehavior::loadPostProcess( void )
{
	UpdateModule::loadPostProcess();
}
