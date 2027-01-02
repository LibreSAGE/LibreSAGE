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

// FILE: CastleBehavior.h /////////////////////////////////////////////////////////////////////////
// Desc:   The foundation of a castle or a camp, that unpacks the buildings
//         The name of the module comes from the original, that of this file is guessed.
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _CASTLEBEHAVIOR_H_
#define _CASTLEBEHAVIOR_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include <vector>
#include "GameLogic/Object/Update/AIUpdate/FoundationAIUpdate.h"

// The names of the members and types are guessed.

class FXList;

struct CastleToUnpack
{
	AsciiString m_faction;
	AsciiString m_castle;	///< name of a castle, such as Camp_Gondor
	Int m_cost;
	Int m_value;	///< @todo find out what it is

	CastleToUnpack() : m_cost( 0 ), m_value( 0 ) { }
};

struct CastleFactionDecal
{
	AsciiString m_faction;
	AsciiString m_texture;
	Real m_size;

	CastleFactionDecal() : m_size( 0.0f ) { }
};

struct CastlePreBuilt
{
	AsciiString m_object;	///< name of an object
	Int m_count;
};

struct CastleSideAllowed
{
	AsciiString m_side;
	UnsignedInt m_commandSources;	///< a bit for each CommandSourceType

	CastleSideAllowed() : m_commandSources( 0 ) { }
};

//-------------------------------------------------------------------------------------------------
class CastleBehaviorModuleData : public FoundationAIUpdateModuleData
{
public:
	std::vector<AsciiString> m_filterValidOwnedEntries;	///< the types of object it names, see ObjectFilter.cpp
	std::vector<AsciiString> m_filterCrew;	///< the types of object it names, see ObjectFilter.cpp
	AsciiString m_preBuiltPlyr;	///< name of a player
	AsciiString m_decalName;	///< name of a texture
	Real m_decalSize;
	Real m_fadeTime;	///< in seconds
	Real m_unpackDelayTime;	///< in seconds
	Real m_buildTime;	///< in seconds
	Real m_scanDistance;
	Real m_maxCastleRadius;
	UnsignedInt m_crewPrepareTime;
	const FXList* m_crewReleaseFX;
	const FXList* m_crewPrepareFX;
	UnsignedInt m_crewPrepareInterval;
	Bool m_disableStructureRotation;
	Bool m_useTheNewCastleSystemInsteadOfTheClunkyBuildList;
	Bool m_useSecondaryBuildList;
	std::vector<CastleToUnpack> m_castlesToUnpack;
	std::vector<CastleFactionDecal> m_factionDecals;	///< obsolete, the original warns about it
	std::vector<CastlePreBuilt> m_preBuiltList;
	std::vector<CastleSideAllowed> m_sidesAllowed;

	CastleBehaviorModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: the castle is not unpacked */
//-------------------------------------------------------------------------------------------------
class CastleBehavior : public FoundationAIUpdate
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( CastleBehavior, "CastleBehavior" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( CastleBehavior, CastleBehaviorModuleData )

public:

	CastleBehavior( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration

	virtual UpdateSleepTime update();
};

#endif // _CASTLEBEHAVIOR_H_
