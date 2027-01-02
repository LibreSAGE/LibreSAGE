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

// FILE: HitReactionBehavior.cpp //////////////////////////////////////////////////////////////////
// Desc:   Lets an object react to a hit, depending on the damage
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "HitReactionBehavior.h"

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
HitReactionBehaviorModuleData::HitReactionBehaviorModuleData()
{
	m_hitReactionLifeTimer1 = 0;
	m_hitReactionLifeTimer2 = 0;
	m_hitReactionLifeTimer3 = 0;
	m_hitReactionThreshold1 = FLT_MAX;
	m_hitReactionThreshold2 = FLT_MAX;
	m_hitReactionThreshold3 = FLT_MAX;
	m_fastHitsResetReaction = FALSE;
	m_hitsParalyze = FALSE;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void HitReactionBehaviorModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	UpdateModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "HitReactionLifeTimer1", INI::parseDurationUnsignedInt, NULL, offsetof( HitReactionBehaviorModuleData, m_hitReactionLifeTimer1 ) },
		{ "HitReactionLifeTimer2", INI::parseDurationUnsignedInt, NULL, offsetof( HitReactionBehaviorModuleData, m_hitReactionLifeTimer2 ) },
		{ "HitReactionLifeTimer3", INI::parseDurationUnsignedInt, NULL, offsetof( HitReactionBehaviorModuleData, m_hitReactionLifeTimer3 ) },
		{ "HitReactionThreshold1", INI::parseReal, NULL, offsetof( HitReactionBehaviorModuleData, m_hitReactionThreshold1 ) },
		{ "HitReactionThreshold2", INI::parseReal, NULL, offsetof( HitReactionBehaviorModuleData, m_hitReactionThreshold2 ) },
		{ "HitReactionThreshold3", INI::parseReal, NULL, offsetof( HitReactionBehaviorModuleData, m_hitReactionThreshold3 ) },
		{ "FastHitsResetReaction", INI::parseBool, NULL, offsetof( HitReactionBehaviorModuleData, m_fastHitsResetReaction ) },
		{ "HitsParalyze", INI::parseBool, NULL, offsetof( HitReactionBehaviorModuleData, m_hitsParalyze ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
HitReactionBehavior::HitReactionBehavior( Thing *thing, const ModuleData* moduleData ) :
	UpdateModule( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
HitReactionBehavior::~HitReactionBehavior( void )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
UpdateSleepTime HitReactionBehavior::update()
{
	return UPDATE_SLEEP_FOREVER;
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void HitReactionBehavior::crc( Xfer *xfer )
{
	UpdateModule::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void HitReactionBehavior::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	UpdateModule::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void HitReactionBehavior::loadPostProcess( void )
{
	UpdateModule::loadPostProcess();
}
