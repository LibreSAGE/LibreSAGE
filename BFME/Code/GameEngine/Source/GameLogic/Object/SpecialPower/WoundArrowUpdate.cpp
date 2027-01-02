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

// FILE: WoundArrowUpdate.cpp /////////////////////////////////////////////////////////////////////
// Desc:   Wounds a unit, which flees then
//         The name of the module comes from the original, that of this file is guessed.
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "WoundArrowUpdate.h"

// The name of the array is guessed.
static const char *TheForbiddenConditionNames[] =
{
	"MOUNTED",

	NULL
};

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
WoundArrowUpdateModuleData::WoundArrowUpdateModuleData()
{
	m_fleeDistance = 100.0f;
	m_forbiddenConditions = 0;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void WoundArrowUpdateModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	SpecialAbilityUpdateModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "FleeDistance", INI::parseReal, NULL, offsetof( WoundArrowUpdateModuleData, m_fleeDistance ) },
		{ "ForbiddenConditions", INI::parseBitString32, TheForbiddenConditionNames, offsetof( WoundArrowUpdateModuleData, m_forbiddenConditions ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
WoundArrowUpdate::WoundArrowUpdate( Thing *thing, const ModuleData* moduleData ) :
	SpecialAbilityUpdate( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
WoundArrowUpdate::~WoundArrowUpdate( void )
{
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void WoundArrowUpdate::crc( Xfer *xfer )
{
	SpecialAbilityUpdate::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void WoundArrowUpdate::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	SpecialAbilityUpdate::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void WoundArrowUpdate::loadPostProcess( void )
{
	SpecialAbilityUpdate::loadPostProcess();
}
