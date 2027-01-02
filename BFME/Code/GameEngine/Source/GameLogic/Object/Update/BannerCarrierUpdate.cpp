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

// FILE: BannerCarrierUpdate.cpp //////////////////////////////////////////////////////////////////
// Desc:   A banner carrier brings new members to a horde
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "BannerCarrierUpdate.h"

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
/** UnitType:IsengardWargRider Locomotor:SET_MOUNTED ModelState:"USER_2 MOUNTED". The name of this function is guessed. */
//-------------------------------------------------------------------------------------------------
static void parseMorphCondition( INI *ini, void *instance, void *store, const void * /*userData*/ )
{
	BannerMorphCondition condition;
	expectName( ini, "UnitType" );
	INI::parseAsciiString( ini, instance, &condition.m_unitType, NULL );

	const char *token = ini->getNextTokenOrNull( ini->getSepsColon() );
	if( token != NULL && stricmp( token, "Locomotor" ) == 0 )
	{
		INI::parseAsciiString( ini, instance, &condition.m_locomotor, NULL );
		token = ini->getNextTokenOrNull( ini->getSepsColon() );
	}
	if( token != NULL )
	{
		if( stricmp( token, "ModelState" ) != 0 )
		{
			DEBUG_CRASH(( "[LINE: %d - FILE: '%s'] ModelState expected\n", ini->getLineNum(), ini->getFilename().str() ));
			throw INI_INVALID_DATA;
		}
		condition.m_modelState = ini->getNextQuotedAsciiString();
	}
	((std::vector<BannerMorphCondition> *)store)->push_back( condition );
}

//-------------------------------------------------------------------------------------------------
/** Level:1 SubObject:Hide:Adornment SubObject:Show:Glow. The name of this function is guessed. */
//-------------------------------------------------------------------------------------------------
static void parseExpLevelDraw( INI *ini, void * /*instance*/, void *store, const void * /*userData*/ )
{
	BannerExpLevelDraw draw;
	expectName( ini, "Level" );
	draw.m_level = INI::scanInt( ini->getNextToken( ini->getSepsColon() ) );
	for( const char *token = ini->getNextTokenOrNull( ini->getSepsColon() ); token; token = ini->getNextTokenOrNull( ini->getSepsColon() ) )
	{
		if( stricmp( token, "SubObject" ) != 0 )
		{
			DEBUG_CRASH(( "[LINE: %d - FILE: '%s'] SubObject expected\n", ini->getLineNum(), ini->getFilename().str() ));
			throw INI_INVALID_DATA;
		}
		Bool show = stricmp( ini->getNextToken( ini->getSepsColon() ), "Show" ) == 0;
		AsciiString name = ini->getNextToken( ini->getSepsColon() );
		(show ? draw.m_showSubObjects : draw.m_hideSubObjects).push_back( name );
	}
	((std::vector<BannerExpLevelDraw> *)store)->push_back( draw );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
BannerCarrierUpdateModuleData::BannerCarrierUpdateModuleData()
{
	m_idleSpawnRate = 15 * LOGICFRAMES_PER_SECOND;
	m_meleeFreeUnitSpawnTime = 10 * LOGICFRAMES_PER_SECOND;
	m_diedRespawnTime = 10 * LOGICFRAMES_PER_SECOND;
	m_meleeFreeBannerReSpawnTime = 10 * LOGICFRAMES_PER_SECOND;
	m_bannerMorphFX = NULL;
	m_unitSpawnFX = NULL;
	m_replenishNearbyHorde = FALSE;
	m_replenishAllNearbyHordes = FALSE;
	m_scanHordeDistance = 0.0f;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void BannerCarrierUpdateModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	UpdateModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "IdleSpawnRate", INI::parseDurationUnsignedInt, NULL, offsetof( BannerCarrierUpdateModuleData, m_idleSpawnRate ) },
		{ "MeleeFreeUnitSpawnTime", INI::parseDurationUnsignedInt, NULL, offsetof( BannerCarrierUpdateModuleData, m_meleeFreeUnitSpawnTime ) },
		{ "DiedRespawnTime", INI::parseDurationUnsignedInt, NULL, offsetof( BannerCarrierUpdateModuleData, m_diedRespawnTime ) },
		{ "MeleeFreeBannerReSpawnTime", INI::parseDurationUnsignedInt, NULL, offsetof( BannerCarrierUpdateModuleData, m_meleeFreeBannerReSpawnTime ) },
		{ "BannerMorphFX", INI::parseFXList, NULL, offsetof( BannerCarrierUpdateModuleData, m_bannerMorphFX ) },
		{ "UnitSpawnFX", INI::parseFXList, NULL, offsetof( BannerCarrierUpdateModuleData, m_unitSpawnFX ) },
		{ "ReplenishNearbyHorde", INI::parseBool, NULL, offsetof( BannerCarrierUpdateModuleData, m_replenishNearbyHorde ) },
		{ "ReplenishAllNearbyHordes", INI::parseBool, NULL, offsetof( BannerCarrierUpdateModuleData, m_replenishAllNearbyHordes ) },
		{ "ScanHordeDistance", INI::parseReal, NULL, offsetof( BannerCarrierUpdateModuleData, m_scanHordeDistance ) },
		{ "MorphCondition", parseMorphCondition, NULL, offsetof( BannerCarrierUpdateModuleData, m_morphConditions ) },
		{ "ExpLevelDraw", parseExpLevelDraw, NULL, offsetof( BannerCarrierUpdateModuleData, m_expLevelDraws ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
BannerCarrierUpdate::BannerCarrierUpdate( Thing *thing, const ModuleData* moduleData ) :
	UpdateModule( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
BannerCarrierUpdate::~BannerCarrierUpdate( void )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
UpdateSleepTime BannerCarrierUpdate::update()
{
	return UPDATE_SLEEP_FOREVER;
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void BannerCarrierUpdate::crc( Xfer *xfer )
{
	UpdateModule::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void BannerCarrierUpdate::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	UpdateModule::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void BannerCarrierUpdate::loadPostProcess( void )
{
	UpdateModule::loadPostProcess();
}
