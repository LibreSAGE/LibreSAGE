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

// FILE: DynamicPortalBehaviour.cpp ///////////////////////////////////////////////////////////////
// Desc:   A way for units over a wall, such as with ladders or a siege tower
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "DynamicPortalBehaviour.h"

static const char *TheDynamicPortalWayPointTypeNames[] =		// the name is guessed
{
	"Walk",
	"Climb",
	"PreClimb",

	NULL
};

//-------------------------------------------------------------------------------------------------
/** Index:0 Type:PreClimb. The name of this function is guessed. */
//-------------------------------------------------------------------------------------------------
static void parseWayPoint( INI *ini, void * /*instance*/, void *store, const void * /*userData*/ )
{
	DynamicPortalWayPoint wayPoint;
	wayPoint.m_index = INI::scanInt( ini->getNextSubToken( "Index" ) );
	wayPoint.m_type = (DynamicPortalWayPointType)INI::scanIndexList( ini->getNextSubToken( "Type" ), TheDynamicPortalWayPointTypeNames );
	((std::vector<DynamicPortalWayPoint> *)store)->push_back( wayPoint );
}

//-------------------------------------------------------------------------------------------------
/** From:0 Via:4 Via:5 To:3. The name of this function is guessed. */
//-------------------------------------------------------------------------------------------------
static void parseLink( INI *ini, void * /*instance*/, void *store, const void * /*userData*/ )
{
	DynamicPortalLink link;
	link.push_back( INI::scanInt( ini->getNextSubToken( "From" ) ) );
	while( stricmp( ini->getNextToken( ini->getSepsColon() ), "Via" ) == 0 )
		link.push_back( INI::scanInt( ini->getNextToken( ini->getSepsColon() ) ) );
	// this was the name of the last one, To
	link.push_back( INI::scanInt( ini->getNextToken( ini->getSepsColon() ) ) );
	((std::vector<DynamicPortalLink> *)store)->push_back( link );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
DynamicPortalBehaviourModuleData::DynamicPortalBehaviourModuleData()
{
	m_numberOfBones = 0;
	m_generateNow = FALSE;
	m_allowEnemies = FALSE;
	m_aboveWall = 0xFFFFFFFF;
	m_topAttackPos.zero();
	m_topAttackRadius = 5.0f;
	m_activationDelaySeconds = 0.0f;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void DynamicPortalBehaviourModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	BehaviorModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "BonePrefix", INI::parseAsciiString, NULL, offsetof( DynamicPortalBehaviourModuleData, m_bonePrefix ) },
		{ "NumberOfBones", INI::parseInt, NULL, offsetof( DynamicPortalBehaviourModuleData, m_numberOfBones ) },
		{ "AllowKindOf", KindOfMaskType::parseFromINI, NULL, offsetof( DynamicPortalBehaviourModuleData, m_allowKindOf ) },
		{ "RejectKindOf", KindOfMaskType::parseFromINI, NULL, offsetof( DynamicPortalBehaviourModuleData, m_rejectKindOf ) },
		{ "WallBoundsMesh", INI::parseAsciiString, NULL, offsetof( DynamicPortalBehaviourModuleData, m_wallBoundsMesh ) },
		{ "GenerateNow", INI::parseBool, NULL, offsetof( DynamicPortalBehaviourModuleData, m_generateNow ) },
		{ "AllowEnemies", INI::parseBool, NULL, offsetof( DynamicPortalBehaviourModuleData, m_allowEnemies ) },
		{ "AboveWall", INI::parseUnsignedInt, NULL, offsetof( DynamicPortalBehaviourModuleData, m_aboveWall ) },
		{ "TopAttackPos", INI::parseCoord3D, NULL, offsetof( DynamicPortalBehaviourModuleData, m_topAttackPos ) },
		{ "TopAttackRadius", INI::parseReal, NULL, offsetof( DynamicPortalBehaviourModuleData, m_topAttackRadius ) },
		{ "ActivationDelaySeconds", INI::parseReal, NULL, offsetof( DynamicPortalBehaviourModuleData, m_activationDelaySeconds ) },
		{ "WayPoint", parseWayPoint, NULL, offsetof( DynamicPortalBehaviourModuleData, m_wayPoints ) },
		{ "Link", parseLink, NULL, offsetof( DynamicPortalBehaviourModuleData, m_links ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
	p.add( UpgradeMuxData::getFieldParse(), offsetof( DynamicPortalBehaviourModuleData, m_upgradeMuxData ) );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
DynamicPortalBehaviour::DynamicPortalBehaviour( Thing *thing, const ModuleData* moduleData ) :
	BehaviorModule( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
DynamicPortalBehaviour::~DynamicPortalBehaviour( void )
{
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void DynamicPortalBehaviour::crc( Xfer *xfer )
{
	BehaviorModule::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void DynamicPortalBehaviour::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	BehaviorModule::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void DynamicPortalBehaviour::loadPostProcess( void )
{
	BehaviorModule::loadPostProcess();
}
