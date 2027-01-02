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

// FILE: CastleBehavior.cpp ///////////////////////////////////////////////////////////////////////
// Desc:   The foundation of a castle or a camp, that unpacks the buildings
//         The name of the module comes from the original, that of this file is guessed.
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "CastleBehavior.h"

// The name of the array is guessed.
static const char *commandSourceNames[] =
{
	"FROM_PLAYER",
	"FROM_SCRIPT",
	"FROM_AI",

	NULL
};

//-------------------------------------------------------------------------------------------------
/** <faction> <castle> [<cost> [<number>]]. The name of this function is guessed. */
//-------------------------------------------------------------------------------------------------
static void parseCastleToUnpack( INI *ini, void *instance, void *store, const void * /*userData*/ )
{
	CastleToUnpack unpack;
	unpack.m_faction = ini->getNextToken();
	unpack.m_castle = ini->getNextToken();
	const char *token = ini->getNextTokenOrNull();
	if( token != NULL )
	{
		unpack.m_cost = INI::scanInt( token );
		token = ini->getNextTokenOrNull();
		if( token != NULL )
			unpack.m_value = INI::scanInt( token );
	}
	((std::vector<CastleToUnpack> *)store)->push_back( unpack );
}

//-------------------------------------------------------------------------------------------------
/** <faction> <texture> [<size>]. As in the original, it is ignored without a size. The name of this function is guessed. */
//-------------------------------------------------------------------------------------------------
static void parseFactionDecal( INI *ini, void *instance, void *store, const void * /*userData*/ )
{
	CastleFactionDecal decal;
	decal.m_faction = ini->getNextToken();
	decal.m_texture = ini->getNextToken();
	const char *size = ini->getNextTokenOrNull();
	if( size != NULL )
	{
		decal.m_size = INI::scanReal( size );
		((std::vector<CastleFactionDecal> *)store)->push_back( decal );
	}
}

//-------------------------------------------------------------------------------------------------
/** <object> <count>. As in the original, it is ignored without a count. The name of this function is guessed. */
//-------------------------------------------------------------------------------------------------
static void parsePreBuiltList( INI *ini, void *instance, void *store, const void * /*userData*/ )
{
	CastlePreBuilt preBuilt;
	preBuilt.m_object = ini->getNextToken();
	const char *count = ini->getNextTokenOrNull();
	if( count != NULL )
	{
		preBuilt.m_count = INI::scanInt( count );
		((std::vector<CastlePreBuilt> *)store)->push_back( preBuilt );
	}
}

//-------------------------------------------------------------------------------------------------
/** <side> <command source> ... The name of this function is guessed. */
//-------------------------------------------------------------------------------------------------
static void parseSideAllowed( INI *ini, void *instance, void *store, const void * /*userData*/ )
{
	CastleSideAllowed side;
	side.m_side = ini->getNextToken();
	INI::parseBitString32( ini, instance, &side.m_commandSources, commandSourceNames );
	((std::vector<CastleSideAllowed> *)store)->push_back( side );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
CastleBehaviorModuleData::CastleBehaviorModuleData()
{
	m_decalSize = 1.0f;
	m_fadeTime = 2.0f;
	m_unpackDelayTime = 2.0f;
	m_buildTime = 5.0f;
	m_scanDistance = 100.0f;
	m_maxCastleRadius = 0.0f;
	m_crewPrepareTime = 18 * LOGICFRAMES_PER_SECOND / 5;
	m_crewReleaseFX = NULL;
	m_crewPrepareFX = NULL;
	m_crewPrepareInterval = 2 * LOGICFRAMES_PER_SECOND;
	m_disableStructureRotation = FALSE;
	m_useTheNewCastleSystemInsteadOfTheClunkyBuildList = FALSE;
	m_useSecondaryBuildList = FALSE;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void CastleBehaviorModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	FoundationAIUpdateModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "FilterValidOwnedEntries", INI::parseAsciiStringVector, NULL, offsetof( CastleBehaviorModuleData, m_filterValidOwnedEntries ) },
		{ "FilterCrew", INI::parseAsciiStringVector, NULL, offsetof( CastleBehaviorModuleData, m_filterCrew ) },
		{ "PreBuiltPlyr", INI::parseAsciiString, NULL, offsetof( CastleBehaviorModuleData, m_preBuiltPlyr ) },
		{ "DecalName", INI::parseAsciiString, NULL, offsetof( CastleBehaviorModuleData, m_decalName ) },
		{ "DecalSize", INI::parseReal, NULL, offsetof( CastleBehaviorModuleData, m_decalSize ) },
		{ "FadeTime", INI::parseReal, NULL, offsetof( CastleBehaviorModuleData, m_fadeTime ) },
		{ "UnpackDelayTime", INI::parseReal, NULL, offsetof( CastleBehaviorModuleData, m_unpackDelayTime ) },
		{ "BuildTime", INI::parseReal, NULL, offsetof( CastleBehaviorModuleData, m_buildTime ) },
		{ "ScanDistance", INI::parseReal, NULL, offsetof( CastleBehaviorModuleData, m_scanDistance ) },
		{ "MaxCastleRadius", INI::parseReal, NULL, offsetof( CastleBehaviorModuleData, m_maxCastleRadius ) },
		{ "CrewPrepareTime", INI::parseDurationUnsignedInt, NULL, offsetof( CastleBehaviorModuleData, m_crewPrepareTime ) },
		{ "CrewReleaseFX", INI::parseFXList, NULL, offsetof( CastleBehaviorModuleData, m_crewReleaseFX ) },
		{ "CrewPrepareFX", INI::parseFXList, NULL, offsetof( CastleBehaviorModuleData, m_crewPrepareFX ) },
		{ "CrewPrepareInterval", INI::parseDurationUnsignedInt, NULL, offsetof( CastleBehaviorModuleData, m_crewPrepareInterval ) },
		{ "DisableStructureRotation", INI::parseBool, NULL, offsetof( CastleBehaviorModuleData, m_disableStructureRotation ) },
		{ "UseTheNewCastleSystemInsteadOfTheClunkyBuildList", INI::parseBool, NULL, offsetof( CastleBehaviorModuleData, m_useTheNewCastleSystemInsteadOfTheClunkyBuildList ) },
		{ "UseSecondaryBuildList", INI::parseBool, NULL, offsetof( CastleBehaviorModuleData, m_useSecondaryBuildList ) },
		{ "CastleToUnpackForFaction", parseCastleToUnpack, NULL, offsetof( CastleBehaviorModuleData, m_castlesToUnpack ) },
		{ "FactionDecal", parseFactionDecal, NULL, offsetof( CastleBehaviorModuleData, m_factionDecals ) },
		{ "PreBuiltList", parsePreBuiltList, NULL, offsetof( CastleBehaviorModuleData, m_preBuiltList ) },
		{ "SidesAllowed", parseSideAllowed, NULL, offsetof( CastleBehaviorModuleData, m_sidesAllowed ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
CastleBehavior::CastleBehavior( Thing *thing, const ModuleData* moduleData ) :
	FoundationAIUpdate( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
CastleBehavior::~CastleBehavior( void )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
UpdateSleepTime CastleBehavior::update()
{
	return UPDATE_SLEEP_FOREVER;
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void CastleBehavior::crc( Xfer *xfer )
{
	FoundationAIUpdate::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void CastleBehavior::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	FoundationAIUpdate::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void CastleBehavior::loadPostProcess( void )
{
	FoundationAIUpdate::loadPostProcess();
}
