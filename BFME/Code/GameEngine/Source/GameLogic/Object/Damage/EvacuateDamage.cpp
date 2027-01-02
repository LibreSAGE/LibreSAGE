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

// FILE: EvacuateDamage.cpp ///////////////////////////////////////////////////////////////////////
// Desc:   Makes the units leave a building that is hit by a certain weapon or too much damage
//         The name of the module comes from the original, that of this file is guessed.
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "EvacuateDamage.h"

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
EvacuateDamageModuleData::EvacuateDamageModuleData()
{
	m_damageTypeToTrack = DAMAGE_PIERCE;
	m_damageToPanicThreshold = 0.1f;
	m_trackingFrames = 6;		// as in the original, which counts in its own frames
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void EvacuateDamageModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	DamageModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "WeaponThatCausesEvacuation", INI::parseAsciiString, NULL, offsetof( EvacuateDamageModuleData, m_weaponThatCausesEvacuation ) },
		{ "DamageTypeToTrack", DamageTypeFlags::parseSingleBitFromINI, NULL, offsetof( EvacuateDamageModuleData, m_damageTypeToTrack ) },
		{ "DamageToPanicThreshold", INI::parsePercentToReal, NULL, offsetof( EvacuateDamageModuleData, m_damageToPanicThreshold ) },
		{ "TrackingTimeSpan", INI::parseDurationUnsignedInt, NULL, offsetof( EvacuateDamageModuleData, m_trackingFrames ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
EvacuateDamage::EvacuateDamage( Thing *thing, const ModuleData* moduleData ) :
	DamageModule( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
EvacuateDamage::~EvacuateDamage( void )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void EvacuateDamage::onDamage( DamageInfo * /*damageInfo*/ )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void EvacuateDamage::onHealing( DamageInfo * /*damageInfo*/ )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void EvacuateDamage::onBodyDamageStateChange( const DamageInfo* /*damageInfo*/, BodyDamageType /*oldState*/, BodyDamageType /*newState*/ )
{
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void EvacuateDamage::crc( Xfer *xfer )
{
	DamageModule::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void EvacuateDamage::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	DamageModule::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void EvacuateDamage::loadPostProcess( void )
{
	DamageModule::loadPostProcess();
}
