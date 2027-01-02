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

// FILE: AnimalAIUpdate.cpp ///////////////////////////////////////////////////////////////////////
// Desc:   Lets an animal wander around and flee
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "AnimalAIUpdate.h"

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
AnimalAIUpdateModuleData::AnimalAIUpdateModuleData()
{
	m_fleeRange = 20;
	m_fleeDistance = 100;
	m_wanderPercentage = 50;
	m_maxWanderDistance = 10;
	m_maxWanderRadius = 10;
	m_updateTimer = 10;
	m_afraidOfCastles = TRUE;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void AnimalAIUpdateModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	AIUpdateModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "FleeRange", INI::parseInt, NULL, offsetof( AnimalAIUpdateModuleData, m_fleeRange ) },
		{ "FleeDistance", INI::parseInt, NULL, offsetof( AnimalAIUpdateModuleData, m_fleeDistance ) },
		{ "WanderPercentage", INI::parseInt, NULL, offsetof( AnimalAIUpdateModuleData, m_wanderPercentage ) },
		{ "MaxWanderDistance", INI::parseInt, NULL, offsetof( AnimalAIUpdateModuleData, m_maxWanderDistance ) },
		{ "MaxWanderRadius", INI::parseInt, NULL, offsetof( AnimalAIUpdateModuleData, m_maxWanderRadius ) },
		{ "UpdateTimer", INI::parseInt, NULL, offsetof( AnimalAIUpdateModuleData, m_updateTimer ) },
		{ "AfraidOfCastles", INI::parseBool, NULL, offsetof( AnimalAIUpdateModuleData, m_afraidOfCastles ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
AnimalAIUpdate::AnimalAIUpdate( Thing *thing, const ModuleData* moduleData ) :
	AIUpdateInterface( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
AnimalAIUpdate::~AnimalAIUpdate( void )
{
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void AnimalAIUpdate::crc( Xfer *xfer )
{
	AIUpdateInterface::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void AnimalAIUpdate::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	AIUpdateInterface::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void AnimalAIUpdate::loadPostProcess( void )
{
	AIUpdateInterface::loadPostProcess();
}
