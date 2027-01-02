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

// FILE: ReflectDamage.h //////////////////////////////////////////////////////////////////////////
// Desc:   Returns a part of the damage to the attacker
//         The name of the module comes from the original, that of this file is guessed.
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _REFLECTDAMAGE_H_
#define _REFLECTDAMAGE_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "GameLogic/Module/DamageModule.h"

// The names of the members are guessed.

//-------------------------------------------------------------------------------------------------
class ReflectDamageModuleData : public DamageModuleData
{
public:
	DamageTypeFlags m_damageTypesToReflect;
	Real m_reflectDamagePercentage;
	Real m_minimumDamageToReflect;

	ReflectDamageModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: no damage is returned */
//-------------------------------------------------------------------------------------------------
class ReflectDamage : public DamageModule
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( ReflectDamage, "ReflectDamage" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( ReflectDamage, ReflectDamageModuleData )

public:

	ReflectDamage( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration

	virtual void onDamage( DamageInfo *damageInfo );
	virtual void onHealing( DamageInfo *damageInfo );
	virtual void onBodyDamageStateChange( const DamageInfo* damageInfo, BodyDamageType oldState, BodyDamageType newState );
};

#endif // _REFLECTDAMAGE_H_
