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

// FILE: HordeContain.h ///////////////////////////////////////////////////////////////////////////
// Desc:   Keeps the members of a horde together in a formation
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _HORDECONTAIN_H_
#define _HORDECONTAIN_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include <vector>
#include "Common/AudioEventRTS.h"
#include "GameLogic/WeaponSetFlags.h"
#include "GameLogic/Module/TransportContain.h"

// The names of the members and types are guessed.

struct HordePosition
{
	Coord3D m_position;
	Real m_facing;	///< in radians

	HordePosition() : m_facing( 0.0f ) { m_position.zero(); }
};

struct HordeRankInfo
{
	Int m_rankNumber;
	AsciiString m_unitType;	///< name of an object
	std::vector<HordePosition> m_positions;
	WeaponSetFlags m_grantedWeaponConditions;
	WeaponSetFlags m_revokedWeaponConditions;

	HordeRankInfo() : m_rankNumber( 0 ) { }
};

struct HordeCombo
{
	AsciiString m_target;	///< name of the other horde
	AsciiString m_result;	///< name of the horde they become
	AudioEventRTS m_initiateVoice;
	AudioEventRTS m_initiateVoice2;
};

struct HordeSplit
{
	AsciiString m_splitResult;	///< name of a horde
	AsciiString m_unitType;	///< name of an object
	Int m_rankNumber;

	HordeSplit() : m_rankNumber( 0 ) { }
};

struct HordeBannerCarrierPosition
{
	AsciiString m_unitType;	///< name of an object
	Coord2D m_position;
};

//-------------------------------------------------------------------------------------------------
class HordeContainModuleData : public TransportContainModuleData
{
public:
	Bool m_thisFormationIsTheMainFormation;
	AsciiString m_alternateFormation;	///< name of an object
	Coord2D m_randomOffset;
	Coord3D m_leaderPosition;
	std::vector<AsciiString> m_leadersAllowed;	///< names of objects
	std::vector<AsciiString> m_bannerCarriersAllowed;	///< names of objects
	Int m_leaderRank;
	UnsignedInt m_backUpMinDelayTime;
	UnsignedInt m_backUpMaxDelayTime;
	Real m_backUpMinDistance;
	Real m_backUpMaxDistance;
	Real m_backupPercentage;
	Real m_cowerRadius;
	std::vector<AsciiString> m_attributeModifiers;	///< names of ModifierLists
	Bool m_usePorcupineBody;
	Bool m_machineAllowed;
	AsciiString m_machineType;	///< name of an object
	Bool m_useSlowHordeMovement;
	Real m_narrowPassageScale;
	Real m_meleeAttackLeashDistance;
	AsciiString m_evaEventLastMemberDeath;	///< name of an EvaEvent
	Bool m_rankSplit;
	Int m_splitHordeNumber;
	Bool m_notComboFormation;
	Bool m_updateWeaponSetFlagsOnHordeToo;
	Bool m_useMarchingAnims;
	std::vector<HordeRankInfo> m_rankInfos;
	std::vector<Int> m_ranksThatStopAdvance;
	std::vector<Int> m_ranksToReleaseWhenAttacking;
	std::vector<Int> m_ranksToJustFreeWhenAttacking;
	std::vector<HordeCombo> m_comboHordes;
	std::vector<HordeSplit> m_splitHordes;
	std::vector<HordeBannerCarrierPosition> m_bannerCarrierPositions;
	Int m_forcedLocomotorSet;	///< a LocomotorSetType or -1

	HordeContainModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: it behaves like a TransportContain, so the units are inside. There is no formation yet */
//-------------------------------------------------------------------------------------------------
class HordeContain : public TransportContain
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( HordeContain, "HordeContain" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( HordeContain, HordeContainModuleData )

public:

	HordeContain( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration
};

#endif // _HORDECONTAIN_H_
