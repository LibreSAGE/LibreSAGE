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

// FILE: DetachableRiderUpdate.cpp ////////////////////////////////////////////////////////////////
// Desc:   A rider and a mount that can die separately
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#define DEFINE_WEAPONSLOTTYPE_NAMES
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "Common/ModelState.h"
#include "DetachableRiderUpdate.h"

//-------------------------------------------------------------------------------------------------
/** Reads the name in front of the next value. The name of this function is guessed. */
//-------------------------------------------------------------------------------------------------
static void expectName( INI *ini, const char *name )
{
	if( stricmp( ini->getNextToken( ini->getSepsColon() ), name ) != 0 )
	{
		DEBUG_CRASH(( "[LINE: %d - FILE: '%s'] %s expected\n", ini->getLineNum(), ini->getFilename().str(), name ));
		throw INI_INVALID_DATA;
	}
}

//-------------------------------------------------------------------------------------------------
/** AnimState:DEATH_2 AnimTime:3000 RiderOCL:OCL_RohirrimSpawnDeadRider. The name of this function is guessed. */
//-------------------------------------------------------------------------------------------------
static void parseDeathEntry( INI *ini, void *instance, void *store, const void * /*userData*/ )
{
	RiderDeathEntry entry;
	expectName( ini, "AnimState" );
	entry.m_modelCondition = INI::scanIndexList( ini->getNextToken( ini->getSepsColon() ), ModelConditionFlags::getBitNames() );
	expectName( ini, "AnimTime" );
	INI::parseDurationUnsignedInt( ini, instance, &entry.m_time, NULL );
	expectName( ini, "RiderOCL" );
	INI::parseObjectCreationList( ini, instance, &entry.m_riderOCL, NULL );
	((std::vector<RiderDeathEntry> *)store)->push_back( entry );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
DetachableRiderUpdateModuleData::DetachableRiderUpdateModuleData()
{
	m_riderlessHordeFlees = FALSE;
	m_removeRiderlessFromHorde = FALSE;
	m_riderlessWeaponSlot = PRIMARY_WEAPON;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void DetachableRiderUpdateModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	UpdateModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "RiderSubObjects", INI::parseAsciiStringVector, NULL, offsetof( DetachableRiderUpdateModuleData, m_riderSubObjects ) },
		{ "RiderlessHordeFlees", INI::parseBool, NULL, offsetof( DetachableRiderUpdateModuleData, m_riderlessHordeFlees ) },
		{ "RemoveRiderlessFromHorde", INI::parseBool, NULL, offsetof( DetachableRiderUpdateModuleData, m_removeRiderlessFromHorde ) },
		{ "RiderlessWeaponSlot", INI::parseLookupList, TheWeaponSlotTypeNamesLookupList, offsetof( DetachableRiderUpdateModuleData, m_riderlessWeaponSlot ) },
		{ "DeathEntry", parseDeathEntry, NULL, offsetof( DetachableRiderUpdateModuleData, m_deathEntries ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
DetachableRiderUpdate::DetachableRiderUpdate( Thing *thing, const ModuleData* moduleData ) :
	UpdateModule( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
DetachableRiderUpdate::~DetachableRiderUpdate( void )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
UpdateSleepTime DetachableRiderUpdate::update()
{
	return UPDATE_SLEEP_FOREVER;
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void DetachableRiderUpdate::crc( Xfer *xfer )
{
	UpdateModule::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void DetachableRiderUpdate::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	UpdateModule::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void DetachableRiderUpdate::loadPostProcess( void )
{
	UpdateModule::loadPostProcess();
}
