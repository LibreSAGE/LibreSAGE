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

// FILE: HeroModeSpecialAbilityUpdate.cpp /////////////////////////////////////////////////////////
// Desc:   Gives a hero a modifier for some time
//         The name of the module comes from the original, that of this file is guessed.
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "HeroModeSpecialAbilityUpdate.h"

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
HeroModeSpecialAbilityUpdateModuleData::HeroModeSpecialAbilityUpdateModuleData()
{
	m_heroEffectDuration = 0;
	m_useUSERModelcondition = FALSE;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void HeroModeSpecialAbilityUpdateModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	SpecialAbilityUpdateModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "HeroAttributeModifier", INI::parseAsciiString, NULL, offsetof( HeroModeSpecialAbilityUpdateModuleData, m_heroAttributeModifier ) },
		{ "HeroEffectDuration", INI::parseDurationUnsignedInt, NULL, offsetof( HeroModeSpecialAbilityUpdateModuleData, m_heroEffectDuration ) },
		{ "UseUSERModelcondition", INI::parseBool, NULL, offsetof( HeroModeSpecialAbilityUpdateModuleData, m_useUSERModelcondition ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
HeroModeSpecialAbilityUpdate::HeroModeSpecialAbilityUpdate( Thing *thing, const ModuleData* moduleData ) :
	SpecialAbilityUpdate( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
HeroModeSpecialAbilityUpdate::~HeroModeSpecialAbilityUpdate( void )
{
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void HeroModeSpecialAbilityUpdate::crc( Xfer *xfer )
{
	SpecialAbilityUpdate::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void HeroModeSpecialAbilityUpdate::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	SpecialAbilityUpdate::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void HeroModeSpecialAbilityUpdate::loadPostProcess( void )
{
	SpecialAbilityUpdate::loadPostProcess();
}
