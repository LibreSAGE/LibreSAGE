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

// FILE: DynamicPortalBehaviour.h /////////////////////////////////////////////////////////////////
// Desc:   A way for units over a wall, such as with ladders or a siege tower
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _DYNAMICPORTALBEHAVIOUR_H_
#define _DYNAMICPORTALBEHAVIOUR_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include <vector>
#include "GameLogic/Module/UpgradeModule.h"
#include "GameLogic/Module/BehaviorModule.h"

// The names of the members and types are guessed.

//-------------------------------------------------------------------------------------------------
enum DynamicPortalWayPointType
{
	DYNAMICPORTAL_WALK = 0,
	DYNAMICPORTAL_CLIMB,
	DYNAMICPORTAL_PRECLIMB
};

struct DynamicPortalWayPoint
{
	Int m_index;
	DynamicPortalWayPointType m_type;
};

typedef std::vector<Int> DynamicPortalLink;		///< the indices of the way points, from the first to the last

//-------------------------------------------------------------------------------------------------
class DynamicPortalBehaviourModuleData : public BehaviorModuleData
{
public:
	AsciiString m_bonePrefix;
	Int m_numberOfBones;
	KindOfMaskType m_allowKindOf;
	KindOfMaskType m_rejectKindOf;
	AsciiString m_wallBoundsMesh;
	Bool m_generateNow;
	Bool m_allowEnemies;
	UnsignedInt m_aboveWall;	///< index of the first way point on the wall
	Coord3D m_topAttackPos;
	Real m_topAttackRadius;
	Real m_activationDelaySeconds;
	std::vector<DynamicPortalWayPoint> m_wayPoints;
	std::vector<DynamicPortalLink> m_links;
	UpgradeMuxData m_upgradeMuxData;

	DynamicPortalBehaviourModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: nobody gets over the wall. In the original it is an upgrade, die and damage module, too */
//-------------------------------------------------------------------------------------------------
class DynamicPortalBehaviour : public BehaviorModule
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( DynamicPortalBehaviour, "DynamicPortalBehaviour" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( DynamicPortalBehaviour, DynamicPortalBehaviourModuleData )

public:

	DynamicPortalBehaviour( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration
};

#endif // _DYNAMICPORTALBEHAVIOUR_H_
