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

// FILE: FreezingRainSpecialPower.cpp /////////////////////////////////////////////////////////////
// Desc:   Lets it rain on the whole map
//         The name of the module comes from the original, that of this file is guessed.
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "FreezingRainSpecialPower.h"

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
FreezingRainSpecialPowerModuleData::FreezingRainSpecialPowerModuleData()
{
	m_freezingRainRadius = 10.0f;
	m_freezingRainFX = NULL;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void FreezingRainSpecialPowerModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	SpecialPowerModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "FreezingRainRadius", INI::parseReal, NULL, offsetof( FreezingRainSpecialPowerModuleData, m_freezingRainRadius ) },
		{ "FreezingRainFX", INI::parseFXList, NULL, offsetof( FreezingRainSpecialPowerModuleData, m_freezingRainFX ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
FreezingRainSpecialPower::FreezingRainSpecialPower( Thing *thing, const ModuleData* moduleData ) :
	SpecialPowerModule( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
FreezingRainSpecialPower::~FreezingRainSpecialPower( void )
{
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void FreezingRainSpecialPower::crc( Xfer *xfer )
{
	SpecialPowerModule::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void FreezingRainSpecialPower::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	SpecialPowerModule::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void FreezingRainSpecialPower::loadPostProcess( void )
{
	SpecialPowerModule::loadPostProcess();
}
