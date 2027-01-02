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

// FILE: RefundDie.cpp ////////////////////////////////////////////////////////////////////////////
// Desc:   Gives back a part of the cost when an object dies
//         The name of the module comes from the original, that of this file is guessed.
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "RefundDie.h"

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
RefundDieModuleData::RefundDieModuleData()
{
	m_upgradeRequired = NULL;
	m_refundPercent = 0.0f;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void RefundDieModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	DieModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "UpgradeRequired", INI::parseUpgradeTemplate, NULL, offsetof( RefundDieModuleData, m_upgradeRequired ) },
		{ "BuildingRequired", INI::parseAsciiStringVector, NULL, offsetof( RefundDieModuleData, m_buildingRequired ) },
		{ "RefundPercent", INI::parsePercentToReal, NULL, offsetof( RefundDieModuleData, m_refundPercent ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
RefundDie::RefundDie( Thing *thing, const ModuleData* moduleData ) :
	DieModule( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
RefundDie::~RefundDie( void )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void RefundDie::onDie( const DamageInfo * /*damageInfo*/ )
{
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void RefundDie::crc( Xfer *xfer )
{
	DieModule::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void RefundDie::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	DieModule::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void RefundDie::loadPostProcess( void )
{
	DieModule::loadPostProcess();
}
