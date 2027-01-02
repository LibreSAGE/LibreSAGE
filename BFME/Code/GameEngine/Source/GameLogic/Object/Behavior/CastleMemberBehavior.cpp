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

// FILE: CastleMemberBehavior.cpp /////////////////////////////////////////////////////////////////
// Desc:   An object that belongs to a castle or a camp
//         The name of the module comes from the original, that of this file is guessed.
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "CastleMemberBehavior.h"

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
CastleMemberBehaviorModuleData::CastleMemberBehaviorModuleData()
{
	m_campDestroyedOwnerEvaEvent = "CampDestroyed";
	m_campDestroyedAllyEvaEvent = "AllyCampDestroyed";
	m_campDestroyedAttackerEvaEvent = "EnemyCampDestroyed";
	m_beingBuiltSound = NULL;
	m_storeUpgradePrice = FALSE;
	m_countsForEvaCastleBreached = FALSE;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void CastleMemberBehaviorModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	UpdateModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "UnderAttackEvaEvent", INI::parseAsciiString, NULL, offsetof( CastleMemberBehaviorModuleData, m_underAttackEvaEvent ) },
		{ "UnderAttackAllyEvaEvent", INI::parseAsciiString, NULL, offsetof( CastleMemberBehaviorModuleData, m_underAttackAllyEvaEvent ) },
		{ "UnderAttackEvaEventIfKeep", INI::parseAsciiString, NULL, offsetof( CastleMemberBehaviorModuleData, m_underAttackEvaEventIfKeep ) },
		{ "UnderAttackAllyEvaEventIfKeep", INI::parseAsciiString, NULL, offsetof( CastleMemberBehaviorModuleData, m_underAttackAllyEvaEventIfKeep ) },
		{ "CampDestroyedOwnerEvaEvent", INI::parseAsciiString, NULL, offsetof( CastleMemberBehaviorModuleData, m_campDestroyedOwnerEvaEvent ) },
		{ "CampDestroyedAllyEvaEvent", INI::parseAsciiString, NULL, offsetof( CastleMemberBehaviorModuleData, m_campDestroyedAllyEvaEvent ) },
		{ "CampDestroyedAttackerEvaEvent", INI::parseAsciiString, NULL, offsetof( CastleMemberBehaviorModuleData, m_campDestroyedAttackerEvaEvent ) },
		{ "BeingBuiltSound", INI::parseDynamicAudioEventRTS, NULL, offsetof( CastleMemberBehaviorModuleData, m_beingBuiltSound ) },
		{ "StoreUpgradePrice", INI::parseBool, NULL, offsetof( CastleMemberBehaviorModuleData, m_storeUpgradePrice ) },
		{ "CountsForEvaCastleBreached", INI::parseBool, NULL, offsetof( CastleMemberBehaviorModuleData, m_countsForEvaCastleBreached ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
CastleMemberBehavior::CastleMemberBehavior( Thing *thing, const ModuleData* moduleData ) :
	UpdateModule( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
CastleMemberBehavior::~CastleMemberBehavior( void )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
UpdateSleepTime CastleMemberBehavior::update()
{
	return UPDATE_SLEEP_FOREVER;
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void CastleMemberBehavior::crc( Xfer *xfer )
{
	UpdateModule::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void CastleMemberBehavior::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	UpdateModule::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void CastleMemberBehavior::loadPostProcess( void )
{
	UpdateModule::loadPostProcess();
}
