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

// FILE: RampageBehavior.cpp //////////////////////////////////////////////////////////////////////
// Desc:   Lets a wounded unit attack everybody
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "RampageBehavior.h"

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
RampageBehaviorModuleData::RampageBehaviorModuleData()
{
	m_rampageHealthThreshold = 0.0f;
	m_rampageLifeTimer = 0;
	m_rampageAngryLifeTimer = 0;
	m_rampageResetTimer = 0;
	m_rampageEnemyCheckRange = 0.0f;
	m_rampageEnemyThreshold = 0;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void RampageBehaviorModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	UpdateModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "RampageHealthThreshold", INI::parseReal, NULL, offsetof( RampageBehaviorModuleData, m_rampageHealthThreshold ) },
		{ "RampageLifeTimer", INI::parseInt, NULL, offsetof( RampageBehaviorModuleData, m_rampageLifeTimer ) },
		{ "RampageAngryLifeTimer", INI::parseInt, NULL, offsetof( RampageBehaviorModuleData, m_rampageAngryLifeTimer ) },
		{ "RampageResetTimer", INI::parseInt, NULL, offsetof( RampageBehaviorModuleData, m_rampageResetTimer ) },
		{ "RampageEnemyCheckRange", INI::parseReal, NULL, offsetof( RampageBehaviorModuleData, m_rampageEnemyCheckRange ) },
		{ "RampageEnemyThreshold", INI::parseInt, NULL, offsetof( RampageBehaviorModuleData, m_rampageEnemyThreshold ) },
		{ "RequiredUpgrade", INI::parseAsciiStringVector, NULL, offsetof( RampageBehaviorModuleData, m_requiredUpgrades ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
RampageBehavior::RampageBehavior( Thing *thing, const ModuleData* moduleData ) :
	UpdateModule( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
RampageBehavior::~RampageBehavior( void )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
UpdateSleepTime RampageBehavior::update()
{
	return UPDATE_SLEEP_FOREVER;
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void RampageBehavior::crc( Xfer *xfer )
{
	UpdateModule::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void RampageBehavior::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	UpdateModule::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void RampageBehavior::loadPostProcess( void )
{
	UpdateModule::loadPostProcess();
}
