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

// FILE: GiantBirdSlowDeathBehavior.cpp ///////////////////////////////////////////////////////////
// Desc:   Lets a giant bird, such as an eagle, fall down
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "GiantBirdSlowDeathBehavior.h"

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
GiantBirdSlowDeathBehaviorModuleData::GiantBirdSlowDeathBehaviorModuleData()
{
	m_fxHitGround = NULL;
	m_oclHitGround = NULL;
	m_delayFromGroundToFinalDeath = 0.0f;
	m_crashAvoidRadius = 800.0f;
	m_crashAvoidStrength = 0.1f;
	m_needToMaintainFlailingHeight = FALSE;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void GiantBirdSlowDeathBehaviorModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	SlowDeathBehaviorModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "FXHitGround", INI::parseFXList, NULL, offsetof( GiantBirdSlowDeathBehaviorModuleData, m_fxHitGround ) },
		{ "OCLHitGround", INI::parseObjectCreationList, NULL, offsetof( GiantBirdSlowDeathBehaviorModuleData, m_oclHitGround ) },
		{ "DelayFromGroundToFinalDeath", INI::parseDurationReal, NULL, offsetof( GiantBirdSlowDeathBehaviorModuleData, m_delayFromGroundToFinalDeath ) },
		{ "SoundDeathLoop", INI::parseAudioEventRTS, NULL, offsetof( GiantBirdSlowDeathBehaviorModuleData, m_soundDeathLoop ) },
		{ "CrashAvoidKindOfs", KindOfMaskType::parseFromINI, NULL, offsetof( GiantBirdSlowDeathBehaviorModuleData, m_crashAvoidKindOfs ) },
		{ "CrashAvoidRadius", INI::parseReal, NULL, offsetof( GiantBirdSlowDeathBehaviorModuleData, m_crashAvoidRadius ) },
		{ "CrashAvoidStrength", INI::parseReal, NULL, offsetof( GiantBirdSlowDeathBehaviorModuleData, m_crashAvoidStrength ) },
		{ "NeedToMaintainFlailingHeight", INI::parseBool, NULL, offsetof( GiantBirdSlowDeathBehaviorModuleData, m_needToMaintainFlailingHeight ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
GiantBirdSlowDeathBehavior::GiantBirdSlowDeathBehavior( Thing *thing, const ModuleData* moduleData ) :
	SlowDeathBehavior( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
GiantBirdSlowDeathBehavior::~GiantBirdSlowDeathBehavior( void )
{
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void GiantBirdSlowDeathBehavior::crc( Xfer *xfer )
{
	SlowDeathBehavior::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void GiantBirdSlowDeathBehavior::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	SlowDeathBehavior::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void GiantBirdSlowDeathBehavior::loadPostProcess( void )
{
	SlowDeathBehavior::loadPostProcess();
}
