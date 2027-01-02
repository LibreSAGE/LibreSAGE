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

// FILE: ProductionSpeedBonus.cpp /////////////////////////////////////////////////////////////////
// Desc:   Speeds up the production of some objects
//         The name of the module comes from the original, that of this file is guessed.
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "ProductionSpeedBonus.h"

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
ProductionSpeedBonusModuleData::ProductionSpeedBonusModuleData()
{
	m_numberOfFrames = 0;
	m_speedMultiplier = 0.0f;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void ProductionSpeedBonusModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	SpecialPowerModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "NumberOfFrames", INI::parseInt, NULL, offsetof( ProductionSpeedBonusModuleData, m_numberOfFrames ) },
		{ "SpeedMulitplier", INI::parseReal, NULL, offsetof( ProductionSpeedBonusModuleData, m_speedMultiplier ) },
		{ "Type", INI::parseAsciiStringVector, NULL, offsetof( ProductionSpeedBonusModuleData, m_types ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
ProductionSpeedBonus::ProductionSpeedBonus( Thing *thing, const ModuleData* moduleData ) :
	SpecialPowerModule( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
ProductionSpeedBonus::~ProductionSpeedBonus( void )
{
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void ProductionSpeedBonus::crc( Xfer *xfer )
{
	SpecialPowerModule::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void ProductionSpeedBonus::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	SpecialPowerModule::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void ProductionSpeedBonus::loadPostProcess( void )
{
	SpecialPowerModule::loadPostProcess();
}
