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

// FILE: HordeContain.cpp /////////////////////////////////////////////////////////////////////////
// Desc:   Keeps the members of a horde together in a formation
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#define DEFINE_LOCOMOTORSET_NAMES
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "GameLogic/Module/AIUpdate.h"
#include "HordeContain.h"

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
/** The name of this function is guessed. */
//-------------------------------------------------------------------------------------------------
static void unknownName( INI *ini, const char *name )
{
	DEBUG_CRASH(( "[LINE: %d - FILE: '%s'] Unknown name '%s'\n", ini->getLineNum(), ini->getFilename().str(), name ));
	throw INI_INVALID_DATA;
}

//-------------------------------------------------------------------------------------------------
/** <name>:<number>. The name of this function is guessed. */
//-------------------------------------------------------------------------------------------------
static Real parseNamedReal( INI *ini, const char *name )
{
	expectName( ini, name );
	return INI::scanReal( ini->getNextToken( ini->getSepsColon() ) );
}

//-------------------------------------------------------------------------------------------------
/** <rank> ... The name of this function is guessed. */
//-------------------------------------------------------------------------------------------------
static void parseRanks( INI *ini, void *instance, void *store, const void * /*userData*/ )
{
	std::vector<Int> *ranks = (std::vector<Int> *)store;
	ranks->clear();
	for( const char *token = ini->getNextToken(); token != NULL; token = ini->getNextTokenOrNull() )
		ranks->push_back( INI::scanInt( token ) );
}

//-------------------------------------------------------------------------------------------------
/** RankNumber:<rank> UnitType:<object> Position:X:<x> Y:<y> [Z:<z>] [Facing:<degrees>] ...
	* [GrantedWeaponCondition:<conditions> or RevokedWeaponCondition:<conditions>]. The name of this function is guessed. */
//-------------------------------------------------------------------------------------------------
static void parseRankInfo( INI *ini, void *instance, void *store, const void * /*userData*/ )
{
	HordeRankInfo info;
	expectName( ini, "RankNumber" );
	info.m_rankNumber = INI::scanInt( ini->getNextToken( ini->getSepsColon() ) );
	expectName( ini, "UnitType" );
	info.m_unitType = ini->getNextToken( ini->getSepsColon() );

	const char *name;
	while( ( name = ini->getNextTokenOrNull( ini->getSepsColon() ) ) != NULL )
	{
		if( stricmp( name, "Position" ) == 0 )
		{
			HordePosition position;
			position.m_position.x = parseNamedReal( ini, "X" );
			position.m_position.y = parseNamedReal( ini, "Y" );
			info.m_positions.push_back( position );
		}
		else if( stricmp( name, "Z" ) == 0 && !info.m_positions.empty() )
		{
			info.m_positions.back().m_position.z = INI::scanReal( ini->getNextToken( ini->getSepsColon() ) );
		}
		else if( stricmp( name, "Facing" ) == 0 && !info.m_positions.empty() )
		{
			info.m_positions.back().m_facing = INI::scanReal( ini->getNextToken( ini->getSepsColon() ) ) * PI / 180.0f;
		}
		else if( stricmp( name, "GrantedWeaponCondition" ) == 0 )
		{
			while( ( name = ini->getNextTokenOrNull( ini->getSepsColon() ) ) != NULL )
				info.m_grantedWeaponConditions.set( INI::scanIndexList( name, WeaponSetFlags::getBitNames() ) );
			break;
		}
		else if( stricmp( name, "RevokedWeaponCondition" ) == 0 )
		{
			while( ( name = ini->getNextTokenOrNull( ini->getSepsColon() ) ) != NULL )
				info.m_revokedWeaponConditions.set( INI::scanIndexList( name, WeaponSetFlags::getBitNames() ) );
			break;
		}
		else
		{
			unknownName( ini, name );
		}
	}

	((std::vector<HordeRankInfo> *)store)->push_back( info );
}

//-------------------------------------------------------------------------------------------------
/** Target:<horde> Result:<horde> [InitiateVoice:<sound>] [InitiateVoice2:<sound>]. The name of this function is guessed. */
//-------------------------------------------------------------------------------------------------
static void parseComboHorde( INI *ini, void *instance, void *store, const void * /*userData*/ )
{
	HordeCombo combo;
	expectName( ini, "Target" );
	combo.m_target = ini->getNextToken( ini->getSepsColon() );
	expectName( ini, "Result" );
	combo.m_result = ini->getNextToken( ini->getSepsColon() );

	const char *name;
	while( ( name = ini->getNextTokenOrNull( ini->getSepsColon() ) ) != NULL )
	{
		if( stricmp( name, "InitiateVoice" ) == 0 )
			INI::parseAudioEventRTS( ini, instance, &combo.m_initiateVoice, NULL );
		else if( stricmp( name, "InitiateVoice2" ) == 0 )
			INI::parseAudioEventRTS( ini, instance, &combo.m_initiateVoice2, NULL );
		else
			unknownName( ini, name );
	}

	((std::vector<HordeCombo> *)store)->push_back( combo );
}

//-------------------------------------------------------------------------------------------------
/** SplitResult:<horde> UnitType:<object> [RankNumber:<rank>]. The name of this function is guessed. */
//-------------------------------------------------------------------------------------------------
static void parseSplitHorde( INI *ini, void *instance, void *store, const void * /*userData*/ )
{
	HordeSplit split;
	expectName( ini, "SplitResult" );
	split.m_splitResult = ini->getNextToken( ini->getSepsColon() );
	expectName( ini, "UnitType" );
	split.m_unitType = ini->getNextToken( ini->getSepsColon() );

	const char *name = ini->getNextTokenOrNull( ini->getSepsColon() );
	if( name != NULL )
	{
		if( stricmp( name, "RankNumber" ) != 0 )
			unknownName( ini, name );
		split.m_rankNumber = INI::scanInt( ini->getNextToken( ini->getSepsColon() ) );
	}

	((std::vector<HordeSplit> *)store)->push_back( split );
}

//-------------------------------------------------------------------------------------------------
/** UnitType:<object> Pos:X:<x> Y:<y>. The name of this function is guessed. */
//-------------------------------------------------------------------------------------------------
static void parseBannerCarrierPosition( INI *ini, void *instance, void *store, const void * /*userData*/ )
{
	HordeBannerCarrierPosition position;
	expectName( ini, "UnitType" );
	position.m_unitType = ini->getNextToken( ini->getSepsColon() );
	expectName( ini, "Pos" );
	position.m_position.x = parseNamedReal( ini, "X" );
	position.m_position.y = parseNamedReal( ini, "Y" );
	((std::vector<HordeBannerCarrierPosition> *)store)->push_back( position );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
HordeContainModuleData::HordeContainModuleData()
{
	m_thisFormationIsTheMainFormation = TRUE;
	m_randomOffset.x = m_randomOffset.y = 0.0f;
	m_leaderPosition.zero();
	m_leaderRank = 0;
	m_backUpMinDelayTime = 2 * LOGICFRAMES_PER_SECOND / 5;
	m_backUpMaxDelayTime = 3 * LOGICFRAMES_PER_SECOND;
	m_backUpMinDistance = 3.0f;
	m_backUpMaxDistance = 5.0f;
	m_backupPercentage = 0.5f;
	m_cowerRadius = 0.0f;
	m_usePorcupineBody = FALSE;
	m_machineAllowed = FALSE;
	m_useSlowHordeMovement = TRUE;
	m_narrowPassageScale = 0.4f;
	m_meleeAttackLeashDistance = 60.0f;
	m_rankSplit = FALSE;
	m_splitHordeNumber = 0;
	m_notComboFormation = FALSE;
	m_updateWeaponSetFlagsOnHordeToo = FALSE;
	m_useMarchingAnims = FALSE;
	m_forcedLocomotorSet = -1;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void HordeContainModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	TransportContainModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "ThisFormationIsTheMainFormation", INI::parseBool, NULL, offsetof( HordeContainModuleData, m_thisFormationIsTheMainFormation ) },
		{ "AlternateFormation", INI::parseAsciiString, NULL, offsetof( HordeContainModuleData, m_alternateFormation ) },
		{ "RandomOffset", INI::parseCoord2D, NULL, offsetof( HordeContainModuleData, m_randomOffset ) },
		{ "LeaderPosition", INI::parseCoord3D, NULL, offsetof( HordeContainModuleData, m_leaderPosition ) },
		{ "LeadersAllowed", INI::parseAsciiStringVectorAppend, NULL, offsetof( HordeContainModuleData, m_leadersAllowed ) },
		{ "BannerCarriersAllowed", INI::parseAsciiStringVectorAppend, NULL, offsetof( HordeContainModuleData, m_bannerCarriersAllowed ) },
		{ "LeaderRank", INI::parseInt, NULL, offsetof( HordeContainModuleData, m_leaderRank ) },
		{ "BackUpMinDelayTime", INI::parseDurationUnsignedInt, NULL, offsetof( HordeContainModuleData, m_backUpMinDelayTime ) },
		{ "BackUpMaxDelayTime", INI::parseDurationUnsignedInt, NULL, offsetof( HordeContainModuleData, m_backUpMaxDelayTime ) },
		{ "BackUpMinDistance", INI::parseReal, NULL, offsetof( HordeContainModuleData, m_backUpMinDistance ) },
		{ "BackUpMaxDistance", INI::parseReal, NULL, offsetof( HordeContainModuleData, m_backUpMaxDistance ) },
		{ "BackupPercentage", INI::parsePercentToReal, NULL, offsetof( HordeContainModuleData, m_backupPercentage ) },
		{ "CowerRadius", INI::parseReal, NULL, offsetof( HordeContainModuleData, m_cowerRadius ) },
		{ "AttributeModifiers", INI::parseAsciiStringVectorAppend, NULL, offsetof( HordeContainModuleData, m_attributeModifiers ) },
		{ "UsePorcupineBody", INI::parseBool, NULL, offsetof( HordeContainModuleData, m_usePorcupineBody ) },
		{ "MachineAllowed", INI::parseBool, NULL, offsetof( HordeContainModuleData, m_machineAllowed ) },
		{ "MachineType", INI::parseAsciiString, NULL, offsetof( HordeContainModuleData, m_machineType ) },
		{ "UseSlowHordeMovement", INI::parseBool, NULL, offsetof( HordeContainModuleData, m_useSlowHordeMovement ) },
		{ "NarrowPassageScale", INI::parsePercentToReal, NULL, offsetof( HordeContainModuleData, m_narrowPassageScale ) },
		{ "MeleeAttackLeashDistance", INI::parseReal, NULL, offsetof( HordeContainModuleData, m_meleeAttackLeashDistance ) },
		{ "EvaEventLastMemberDeath", INI::parseAsciiString, NULL, offsetof( HordeContainModuleData, m_evaEventLastMemberDeath ) },
		{ "RankSplit", INI::parseBool, NULL, offsetof( HordeContainModuleData, m_rankSplit ) },
		{ "SplitHordeNumber", INI::parseInt, NULL, offsetof( HordeContainModuleData, m_splitHordeNumber ) },
		{ "NotComboFormation", INI::parseBool, NULL, offsetof( HordeContainModuleData, m_notComboFormation ) },
		{ "UpdateWeaponSetFlagsOnHordeToo", INI::parseBool, NULL, offsetof( HordeContainModuleData, m_updateWeaponSetFlagsOnHordeToo ) },
		{ "UseMarchingAnims", INI::parseBool, NULL, offsetof( HordeContainModuleData, m_useMarchingAnims ) },
		{ "RankInfo", parseRankInfo, NULL, offsetof( HordeContainModuleData, m_rankInfos ) },
		{ "RanksThatStopAdvance", parseRanks, NULL, offsetof( HordeContainModuleData, m_ranksThatStopAdvance ) },
		{ "RanksToReleaseWhenAttacking", parseRanks, NULL, offsetof( HordeContainModuleData, m_ranksToReleaseWhenAttacking ) },
		{ "RanksToJustFreeWhenAttacking", parseRanks, NULL, offsetof( HordeContainModuleData, m_ranksToJustFreeWhenAttacking ) },
		{ "ComboHorde", parseComboHorde, NULL, offsetof( HordeContainModuleData, m_comboHordes ) },
		{ "SplitHorde", parseSplitHorde, NULL, offsetof( HordeContainModuleData, m_splitHordes ) },
		{ "BannerCarrierPosition", parseBannerCarrierPosition, NULL, offsetof( HordeContainModuleData, m_bannerCarrierPositions ) },
		{ "ForcedLocomotorSet", INI::parseIndexList, TheLocomotorSetNames, offsetof( HordeContainModuleData, m_forcedLocomotorSet ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
HordeContain::HordeContain( Thing *thing, const ModuleData* moduleData ) :
	TransportContain( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
HordeContain::~HordeContain( void )
{
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void HordeContain::crc( Xfer *xfer )
{
	TransportContain::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void HordeContain::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	TransportContain::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void HordeContain::loadPostProcess( void )
{
	TransportContain::loadPostProcess();
}
