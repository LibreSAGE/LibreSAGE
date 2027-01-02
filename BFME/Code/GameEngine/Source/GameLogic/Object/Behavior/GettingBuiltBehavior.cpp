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

// FILE: GettingBuiltBehavior.cpp /////////////////////////////////////////////////////////////////
// Desc:   Lets a building build, repair and rebuild itself
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "GettingBuiltBehavior.h"

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
GettingBuiltBehaviorModuleData::GettingBuiltBehaviorModuleData()
{
	m_testFaction = FALSE;
	m_spawnTimer = 30.0f;
	m_rebuildWhenDead = FALSE;
	m_healWeapon = NULL;
	m_rebuildTimeSeconds = 60.0f;
	m_selfBuildingLoop = NULL;
	m_selfRepairFromDamageLoop = NULL;
	m_selfRepairFromRubbleLoop = NULL;
	m_percentOfBuildCostToRebuildPristine = 0.25f;
	m_percentOfBuildCostToRebuildDamaged = 0.5f;
	m_percentOfBuildCostToRebuildReallyDamaged = 0.75f;
	m_percentOfBuildCostToRebuildRubble = 1.0f;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void GettingBuiltBehaviorModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	UpdateModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "WorkerName", INI::parseAsciiString, NULL, offsetof( GettingBuiltBehaviorModuleData, m_workerName ) },
		{ "EvilWorkerName", INI::parseAsciiString, NULL, offsetof( GettingBuiltBehaviorModuleData, m_evilWorkerName ) },
		{ "TestFaction", INI::parseBool, NULL, offsetof( GettingBuiltBehaviorModuleData, m_testFaction ) },
		{ "SpawnTimer", INI::parseReal, NULL, offsetof( GettingBuiltBehaviorModuleData, m_spawnTimer ) },
		{ "RebuildWhenDead", INI::parseBool, NULL, offsetof( GettingBuiltBehaviorModuleData, m_rebuildWhenDead ) },
		{ "HealWeapon", INI::parseWeaponTemplate, NULL, offsetof( GettingBuiltBehaviorModuleData, m_healWeapon ) },
		{ "RebuildTimeSeconds", INI::parseReal, NULL, offsetof( GettingBuiltBehaviorModuleData, m_rebuildTimeSeconds ) },
		{ "SelfBuildingLoop", INI::parseDynamicAudioEventRTS, NULL, offsetof( GettingBuiltBehaviorModuleData, m_selfBuildingLoop ) },
		{ "SelfRepairFromDamageLoop", INI::parseDynamicAudioEventRTS, NULL, offsetof( GettingBuiltBehaviorModuleData, m_selfRepairFromDamageLoop ) },
		{ "SelfRepairFromRubbleLoop", INI::parseDynamicAudioEventRTS, NULL, offsetof( GettingBuiltBehaviorModuleData, m_selfRepairFromRubbleLoop ) },
		{ "PercentOfBuildCostToRebuildPristine", INI::parsePercentToReal, NULL, offsetof( GettingBuiltBehaviorModuleData, m_percentOfBuildCostToRebuildPristine ) },
		{ "PercentOfBuildCostToRebuildDamaged", INI::parsePercentToReal, NULL, offsetof( GettingBuiltBehaviorModuleData, m_percentOfBuildCostToRebuildDamaged ) },
		{ "PercentOfBuildCostToRebuildReallyDamaged", INI::parsePercentToReal, NULL, offsetof( GettingBuiltBehaviorModuleData, m_percentOfBuildCostToRebuildReallyDamaged ) },
		{ "PercentOfBuildCostToRebuildRubble", INI::parsePercentToReal, NULL, offsetof( GettingBuiltBehaviorModuleData, m_percentOfBuildCostToRebuildRubble ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
GettingBuiltBehavior::GettingBuiltBehavior( Thing *thing, const ModuleData* moduleData ) :
	UpdateModule( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
GettingBuiltBehavior::~GettingBuiltBehavior( void )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
UpdateSleepTime GettingBuiltBehavior::update()
{
	return UPDATE_SLEEP_FOREVER;
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void GettingBuiltBehavior::crc( Xfer *xfer )
{
	UpdateModule::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void GettingBuiltBehavior::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	UpdateModule::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void GettingBuiltBehavior::loadPostProcess( void )
{
	UpdateModule::loadPostProcess();
}
