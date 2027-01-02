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

// FILE: CritterEmitter.cpp ///////////////////////////////////////////////////////////////////////
// Desc:   Scares up animals, such as birds, when something comes near
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "GameClient/FXList.h"
#include "GameLogic/ObjectCreationList.h"
#include "CritterEmitter.h"

//-------------------------------------------------------------------------------------------------
/** A list of names. The name of this function is guessed. */
//-------------------------------------------------------------------------------------------------
static void parseFXLists( INI *ini, void * /*instance*/, void *store, const void * /*userData*/ )
{
	for( const char *token = ini->getNextToken(); token != NULL; token = ini->getNextTokenOrNull() )
		((std::vector<const FXList*> *)store)->push_back( TheFXListStore->findFXList( token ) );	// could be null! this is OK!
}

//-------------------------------------------------------------------------------------------------
/** A list of names. The name of this function is guessed. */
//-------------------------------------------------------------------------------------------------
static void parseSpawnObjects( INI *ini, void * /*instance*/, void *store, const void * /*userData*/ )
{
	for( const char *token = ini->getNextToken(); token != NULL; token = ini->getNextTokenOrNull() )
		((std::vector<const ObjectCreationList*> *)store)->push_back( TheObjectCreationListStore->findObjectCreationList( token ) );	// could be null! this is OK!
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
CritterEmitterUpdateModuleData::CritterEmitterUpdateModuleData()
{
	m_reloadTime = 0;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void CritterEmitterUpdateModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	UpdateModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "ReloadTime", INI::parseDurationUnsignedInt, NULL, offsetof( CritterEmitterUpdateModuleData, m_reloadTime ) },
		{ "FX", parseFXLists, NULL, offsetof( CritterEmitterUpdateModuleData, m_fxLists ) },
		{ "SpawnObject", parseSpawnObjects, NULL, offsetof( CritterEmitterUpdateModuleData, m_spawnObjects ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
CritterEmitterUpdate::CritterEmitterUpdate( Thing *thing, const ModuleData* moduleData ) :
	UpdateModule( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
CritterEmitterUpdate::~CritterEmitterUpdate( void )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
UpdateSleepTime CritterEmitterUpdate::update()
{
	return UPDATE_SLEEP_FOREVER;
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void CritterEmitterUpdate::crc( Xfer *xfer )
{
	UpdateModule::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void CritterEmitterUpdate::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	UpdateModule::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void CritterEmitterUpdate::loadPostProcess( void )
{
	UpdateModule::loadPostProcess();
}
