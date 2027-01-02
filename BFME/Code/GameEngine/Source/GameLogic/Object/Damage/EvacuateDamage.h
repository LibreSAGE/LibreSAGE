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

// FILE: EvacuateDamage.h /////////////////////////////////////////////////////////////////////////
// Desc:   Makes the units leave a building that is hit by a certain weapon or too much damage
//         The name of the module comes from the original, that of this file is guessed.
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _EVACUATEDAMAGE_H_
#define _EVACUATEDAMAGE_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "GameLogic/Module/DamageModule.h"

// The names of the members are guessed.

//-------------------------------------------------------------------------------------------------
class EvacuateDamageModuleData : public DamageModuleData
{
public:
	AsciiString m_weaponThatCausesEvacuation;	///< the original ignores names of unknown weapons
	DamageType m_damageTypeToTrack;
	Real m_damageToPanicThreshold;			///< part of the health
	UnsignedInt m_trackingFrames;

	EvacuateDamageModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: nobody leaves */
//-------------------------------------------------------------------------------------------------
class EvacuateDamage : public DamageModule
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( EvacuateDamage, "EvacuateDamage" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( EvacuateDamage, EvacuateDamageModuleData )

public:

	EvacuateDamage( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration

	virtual void onDamage( DamageInfo *damageInfo );
	virtual void onHealing( DamageInfo *damageInfo );
	virtual void onBodyDamageStateChange( const DamageInfo* damageInfo, BodyDamageType oldState, BodyDamageType newState );
};

#endif // _EVACUATEDAMAGE_H_
