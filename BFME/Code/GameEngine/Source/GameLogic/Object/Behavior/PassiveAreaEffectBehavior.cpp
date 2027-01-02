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

// FILE: PassiveAreaEffectBehavior.cpp ////////////////////////////////////////////////////////////
// Desc:   Heals the objects around an object or gives them a modifier, such as a statue
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "PassiveAreaEffectBehavior.h"

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
PassiveAreaEffectBehaviorModuleData::PassiveAreaEffectBehaviorModuleData()
{
	m_effectRadius = 200.0f;
	m_pingDelay = 3 * LOGICFRAMES_PER_SECOND;
	m_healPercentPerSecond = 0.0f;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void PassiveAreaEffectBehaviorModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	UpdateModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "EffectRadius", INI::parseReal, NULL, offsetof( PassiveAreaEffectBehaviorModuleData, m_effectRadius ) },
		{ "PingDelay", INI::parseDurationUnsignedInt, NULL, offsetof( PassiveAreaEffectBehaviorModuleData, m_pingDelay ) },
		{ "HealPercentPerSecond", INI::parsePercentToReal, NULL, offsetof( PassiveAreaEffectBehaviorModuleData, m_healPercentPerSecond ) },
		{ "ModifierName", INI::parseAsciiStringVectorAppend, NULL, offsetof( PassiveAreaEffectBehaviorModuleData, m_modifierNames ) },
		{ "AllowFilter", INI::parseAsciiStringVector, NULL, offsetof( PassiveAreaEffectBehaviorModuleData, m_allowFilter ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
PassiveAreaEffectBehavior::PassiveAreaEffectBehavior( Thing *thing, const ModuleData* moduleData ) :
	UpdateModule( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
PassiveAreaEffectBehavior::~PassiveAreaEffectBehavior( void )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
UpdateSleepTime PassiveAreaEffectBehavior::update()
{
	return UPDATE_SLEEP_FOREVER;
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void PassiveAreaEffectBehavior::crc( Xfer *xfer )
{
	UpdateModule::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void PassiveAreaEffectBehavior::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	UpdateModule::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void PassiveAreaEffectBehavior::loadPostProcess( void )
{
	UpdateModule::loadPostProcess();
}
