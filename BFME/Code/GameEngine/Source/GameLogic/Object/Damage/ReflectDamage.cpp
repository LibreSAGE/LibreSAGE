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

// FILE: ReflectDamage.cpp ////////////////////////////////////////////////////////////////////////
// Desc:   Returns a part of the damage to the attacker
//         The name of the module comes from the original, that of this file is guessed.
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "ReflectDamage.h"

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
ReflectDamageModuleData::ReflectDamageModuleData()
{
	m_damageTypesToReflect = DAMAGE_TYPE_FLAGS_NONE;
	m_reflectDamagePercentage = 0.0f;
	m_minimumDamageToReflect = 0.0f;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void ReflectDamageModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	DamageModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "DamageTypesToReflect", INI::parseDamageTypeFlags, NULL, offsetof( ReflectDamageModuleData, m_damageTypesToReflect ) },
		{ "ReflectDamagePercentage", INI::parsePercentToReal, NULL, offsetof( ReflectDamageModuleData, m_reflectDamagePercentage ) },
		{ "MinimumDamageToReflect", INI::parseReal, NULL, offsetof( ReflectDamageModuleData, m_minimumDamageToReflect ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
ReflectDamage::ReflectDamage( Thing *thing, const ModuleData* moduleData ) :
	DamageModule( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
ReflectDamage::~ReflectDamage( void )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void ReflectDamage::onDamage( DamageInfo * /*damageInfo*/ )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void ReflectDamage::onHealing( DamageInfo * /*damageInfo*/ )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void ReflectDamage::onBodyDamageStateChange( const DamageInfo* /*damageInfo*/, BodyDamageType /*oldState*/, BodyDamageType /*newState*/ )
{
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void ReflectDamage::crc( Xfer *xfer )
{
	DamageModule::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void ReflectDamage::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	DamageModule::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void ReflectDamage::loadPostProcess( void )
{
	DamageModule::loadPostProcess();
}
