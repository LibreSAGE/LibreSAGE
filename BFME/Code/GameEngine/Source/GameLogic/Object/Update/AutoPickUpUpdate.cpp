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

// FILE: AutoPickUpUpdate.cpp /////////////////////////////////////////////////////////////////////
// Desc:   Lets a unit pick up things, or eat others, such as a troll with an orc
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "AutoPickUpUpdate.h"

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
/** MyHealth:80% TargetHealth:100% Filter:NONE +ORC. The name of this function is guessed. */
//-------------------------------------------------------------------------------------------------
static void parseEatObjectEntry( INI *ini, void *instance, void *store, const void * /*userData*/ )
{
	EatObjectEntry entry;
	expectName( ini, "MyHealth" );
	INI::parsePercentToReal( ini, instance, &entry.m_myHealth, NULL );
	expectName( ini, "TargetHealth" );
	INI::parsePercentToReal( ini, instance, &entry.m_targetHealth, NULL );
	expectName( ini, "Filter" );
	INI::parseAsciiStringVector( ini, instance, &entry.m_filter, NULL );
	((std::vector<EatObjectEntry> *)store)->push_back( entry );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
AutoPickUpUpdateModuleData::AutoPickUpUpdateModuleData()
{
	m_scanDelayTime = LOGICFRAMES_PER_SECOND;
	m_scanDistance = 300.0f;
	m_bored = FALSE;
	m_autoThrowObject = FALSE;
	m_runFromButton = FALSE;
	m_runFromButtonNumber = 0;
	m_canScanWhileAttackingOrMoving = FALSE;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void AutoPickUpUpdateModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	UpdateModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "ScanDelayTime", INI::parseDurationUnsignedInt, NULL, offsetof( AutoPickUpUpdateModuleData, m_scanDelayTime ) },
		{ "PickUpKindOf", KindOfMaskType::parseFromINI, NULL, offsetof( AutoPickUpUpdateModuleData, m_pickUpKindOf ) },
		{ "ScanDistance", INI::parseReal, NULL, offsetof( AutoPickUpUpdateModuleData, m_scanDistance ) },
		{ "Bored", INI::parseBool, NULL, offsetof( AutoPickUpUpdateModuleData, m_bored ) },
		{ "BoredFilter", INI::parseAsciiStringVector, NULL, offsetof( AutoPickUpUpdateModuleData, m_boredFilter ) },
		{ "AutoThrowObject", INI::parseBool, NULL, offsetof( AutoPickUpUpdateModuleData, m_autoThrowObject ) },
		{ "RunFromButton", INI::parseBool, NULL, offsetof( AutoPickUpUpdateModuleData, m_runFromButton ) },
		{ "RunFromButtonNumber", INI::parseInt, NULL, offsetof( AutoPickUpUpdateModuleData, m_runFromButtonNumber ) },
		{ "CanScanWhileAttackingOrMoving", INI::parseBool, NULL, offsetof( AutoPickUpUpdateModuleData, m_canScanWhileAttackingOrMoving ) },
		{ "EatObjectEntry", parseEatObjectEntry, NULL, offsetof( AutoPickUpUpdateModuleData, m_eatObjectEntries ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
AutoPickUpUpdate::AutoPickUpUpdate( Thing *thing, const ModuleData* moduleData ) :
	UpdateModule( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
AutoPickUpUpdate::~AutoPickUpUpdate( void )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
UpdateSleepTime AutoPickUpUpdate::update()
{
	return UPDATE_SLEEP_FOREVER;
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void AutoPickUpUpdate::crc( Xfer *xfer )
{
	UpdateModule::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void AutoPickUpUpdate::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	UpdateModule::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void AutoPickUpUpdate::loadPostProcess( void )
{
	UpdateModule::loadPostProcess();
}
