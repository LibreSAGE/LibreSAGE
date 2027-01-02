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

// FILE: GiveUpgradeUpdate.cpp ////////////////////////////////////////////////////////////////////
// Desc:   Lets a unit, such as a porter, bring an upgrade to another one
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "GiveUpgradeUpdate.h"

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
GiveUpgradeUpdateModuleData::GiveUpgradeUpdateModuleData()
{
	m_giveUpgradeEffect = NULL;
	m_spawnOutFX = NULL;
	m_fadeOutSpeed = 0.025f;
	m_deliverUpgrade = FALSE;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void GiveUpgradeUpdateModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	SpecialAbilityUpdateModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "GiveUpgradeEffect", INI::parseFXList, NULL, offsetof( GiveUpgradeUpdateModuleData, m_giveUpgradeEffect ) },
		{ "GiveUpgradeSound", INI::parseAudioEventRTS, NULL, offsetof( GiveUpgradeUpdateModuleData, m_giveUpgradeSound ) },
		{ "SpawnOutFX", INI::parseFXList, NULL, offsetof( GiveUpgradeUpdateModuleData, m_spawnOutFX ) },
		{ "FadeOutSpeed", INI::parseReal, NULL, offsetof( GiveUpgradeUpdateModuleData, m_fadeOutSpeed ) },
		{ "DeliverUpgrade", INI::parseBool, NULL, offsetof( GiveUpgradeUpdateModuleData, m_deliverUpgrade ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
GiveUpgradeUpdate::GiveUpgradeUpdate( Thing *thing, const ModuleData* moduleData ) :
	SpecialAbilityUpdate( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
GiveUpgradeUpdate::~GiveUpgradeUpdate( void )
{
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void GiveUpgradeUpdate::crc( Xfer *xfer )
{
	SpecialAbilityUpdate::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void GiveUpgradeUpdate::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	SpecialAbilityUpdate::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void GiveUpgradeUpdate::loadPostProcess( void )
{
	SpecialAbilityUpdate::loadPostProcess();
}
