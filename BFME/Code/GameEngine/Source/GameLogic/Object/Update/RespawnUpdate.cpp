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

// FILE: RespawnUpdate.cpp ////////////////////////////////////////////////////////////////////////
// Desc:   Brings a hero back after his death
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "RespawnUpdate.h"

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
/** AutoSpawn:No Cost:600 Time:12000 Health:100% The name of this function is guessed. */
//-------------------------------------------------------------------------------------------------
static void parseRespawnRules( INI *ini, void *instance, void *store, const void * /*userData*/ )
{
	std::vector<RespawnRule> *rules = (std::vector<RespawnRule> *)store;
	if( !rules->empty() )
	{
		DEBUG_CRASH(( "[LINE: %d - FILE: '%s'] Duplicate RespawnRules\n", ini->getLineNum(), ini->getFilename().str() ));
		throw INI_INVALID_DATA;
	}

	RespawnRule rule;
	rule.m_level = 0;
	expectName( ini, "AutoSpawn" );
	INI::parseBool( ini, instance, &rule.m_autoSpawn, NULL );
	expectName( ini, "Cost" );
	INI::parseUnsignedInt( ini, instance, &rule.m_cost, NULL );
	expectName( ini, "Time" );
	INI::parseInt( ini, instance, &rule.m_time, NULL );
	expectName( ini, "Health" );
	INI::parsePercentToReal( ini, instance, &rule.m_health, NULL );
	rules->push_back( rule );
}

//-------------------------------------------------------------------------------------------------
/** Level:2 Cost:700 Time:14000. What is missing is that of RespawnRules. The name of this function is guessed. */
//-------------------------------------------------------------------------------------------------
static void parseRespawnEntry( INI *ini, void *instance, void *store, const void * /*userData*/ )
{
	std::vector<RespawnRule> *rules = (std::vector<RespawnRule> *)store;
	if( rules->empty() )
	{
		DEBUG_CRASH(( "[LINE: %d - FILE: '%s'] RespawnEntry needs RespawnRules before it\n", ini->getLineNum(), ini->getFilename().str() ));
		throw INI_INVALID_DATA;
	}

	RespawnRule rule = rules->front();
	expectName( ini, "Level" );
	INI::parseUnsignedInt( ini, instance, &rule.m_level, NULL );
	for( std::vector<RespawnRule>::const_iterator it = rules->begin() + 1; it != rules->end(); ++it )
	{
		if( it->m_level == rule.m_level )
		{
			DEBUG_CRASH(( "[LINE: %d - FILE: '%s'] Duplicate RespawnEntry for level %d\n", ini->getLineNum(), ini->getFilename().str(), rule.m_level ));
			throw INI_INVALID_DATA;
		}
	}

	for( const char *token = ini->getNextTokenOrNull( ini->getSepsColon() ); token; token = ini->getNextTokenOrNull( ini->getSepsColon() ) )
	{
		AsciiString name = token;
		if( name.compareNoCase( "AutoSpawn" ) == 0 )
			INI::parseBool( ini, instance, &rule.m_autoSpawn, NULL );
		else if( name.compareNoCase( "Cost" ) == 0 )
			INI::parseUnsignedInt( ini, instance, &rule.m_cost, NULL );
		else if( name.compareNoCase( "Time" ) == 0 )
			INI::parseInt( ini, instance, &rule.m_time, NULL );
		else if( name.compareNoCase( "Health" ) == 0 )
			INI::parsePercentToReal( ini, instance, &rule.m_health, NULL );
		else
		{
			DEBUG_CRASH(( "[LINE: %d - FILE: '%s'] Unknown name '%s'\n", ini->getLineNum(), ini->getFilename().str(), name.str() ));
			throw INI_INVALID_DATA;
		}
	}
	rules->push_back( rule );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
RespawnUpdateModuleData::RespawnUpdateModuleData()
{
	m_deathFX = NULL;
	m_deathAnimationTime = 0;
	m_initialSpawnFX = NULL;
	m_initialSpawnAnimationTime = 0;
	m_respawnFX = NULL;
	m_respawnAnimationTime = 0;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void RespawnUpdateModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	UpdateModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "DeathAnim", ModelConditionFlags::parseFromINI, NULL, offsetof( RespawnUpdateModuleData, m_deathAnim ) },
		{ "DeathFX", INI::parseFXList, NULL, offsetof( RespawnUpdateModuleData, m_deathFX ) },
		{ "DeathAnimationTime", INI::parseDurationUnsignedInt, NULL, offsetof( RespawnUpdateModuleData, m_deathAnimationTime ) },
		{ "InitialSpawnAnim", ModelConditionFlags::parseFromINI, NULL, offsetof( RespawnUpdateModuleData, m_initialSpawnAnim ) },
		{ "InitialSpawnFX", INI::parseFXList, NULL, offsetof( RespawnUpdateModuleData, m_initialSpawnFX ) },
		{ "InitialSpawnAnimationTime", INI::parseDurationUnsignedInt, NULL, offsetof( RespawnUpdateModuleData, m_initialSpawnAnimationTime ) },
		{ "RespawnAnim", ModelConditionFlags::parseFromINI, NULL, offsetof( RespawnUpdateModuleData, m_respawnAnim ) },
		{ "RespawnFX", INI::parseFXList, NULL, offsetof( RespawnUpdateModuleData, m_respawnFX ) },
		{ "RespawnAnimationTime", INI::parseDurationUnsignedInt, NULL, offsetof( RespawnUpdateModuleData, m_respawnAnimationTime ) },
		{ "AutoRespawnAtObjectFilter", INI::parseAsciiStringVector, NULL, offsetof( RespawnUpdateModuleData, m_autoRespawnAtObjectFilter ) },
		{ "ButtonImage", INI::parseAsciiString, NULL, offsetof( RespawnUpdateModuleData, m_buttonImage ) },
		{ "RespawnAsTemplate", INI::parseAsciiString, NULL, offsetof( RespawnUpdateModuleData, m_respawnAsTemplate ) },
		{ "RespawnRules", parseRespawnRules, NULL, offsetof( RespawnUpdateModuleData, m_respawnRules ) },
		{ "RespawnEntry", parseRespawnEntry, NULL, offsetof( RespawnUpdateModuleData, m_respawnRules ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
RespawnUpdate::RespawnUpdate( Thing *thing, const ModuleData* moduleData ) :
	UpdateModule( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
RespawnUpdate::~RespawnUpdate( void )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
UpdateSleepTime RespawnUpdate::update()
{
	return UPDATE_SLEEP_FOREVER;
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void RespawnUpdate::crc( Xfer *xfer )
{
	UpdateModule::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void RespawnUpdate::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	UpdateModule::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void RespawnUpdate::loadPostProcess( void )
{
	UpdateModule::loadPostProcess();
}
