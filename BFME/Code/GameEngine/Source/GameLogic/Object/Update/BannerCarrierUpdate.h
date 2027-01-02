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

// FILE: BannerCarrierUpdate.h ////////////////////////////////////////////////////////////////////
// Desc:   A banner carrier brings new members to a horde
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _BANNERCARRIERUPDATE_H_
#define _BANNERCARRIERUPDATE_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include <vector>
#include "GameLogic/Module/UpdateModule.h"

// The names of the members and types are guessed.

class FXList;

//-------------------------------------------------------------------------------------------------
struct BannerMorphCondition		///< how the carrier looks in a horde of this unit
{
	AsciiString m_unitType;
	AsciiString m_locomotor;		///< may be empty
	AsciiString m_modelState;		///< names of model conditions. May be empty
};

struct BannerExpLevelDraw			///< which subobjects are visible at this level
{
	Int m_level;
	std::vector<AsciiString> m_showSubObjects;
	std::vector<AsciiString> m_hideSubObjects;
};

//-------------------------------------------------------------------------------------------------
class BannerCarrierUpdateModuleData : public UpdateModuleData
{
public:
	UnsignedInt m_idleSpawnRate;
	UnsignedInt m_meleeFreeUnitSpawnTime;
	UnsignedInt m_diedRespawnTime;
	UnsignedInt m_meleeFreeBannerReSpawnTime;
	const FXList* m_bannerMorphFX;
	const FXList* m_unitSpawnFX;
	Bool m_replenishNearbyHorde;
	Bool m_replenishAllNearbyHordes;
	Real m_scanHordeDistance;
	std::vector<BannerMorphCondition> m_morphConditions;
	std::vector<BannerExpLevelDraw> m_expLevelDraws;

	BannerCarrierUpdateModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: nobody comes */
//-------------------------------------------------------------------------------------------------
class BannerCarrierUpdate : public UpdateModule
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( BannerCarrierUpdate, "BannerCarrierUpdate" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( BannerCarrierUpdate, BannerCarrierUpdateModuleData )

public:

	BannerCarrierUpdate( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration

	virtual UpdateSleepTime update();
};

#endif // _BANNERCARRIERUPDATE_H_
