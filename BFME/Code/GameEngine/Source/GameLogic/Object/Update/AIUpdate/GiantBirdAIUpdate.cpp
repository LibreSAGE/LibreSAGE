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

// FILE: GiantBirdAIUpdate.cpp ////////////////////////////////////////////////////////////////////
// Desc:   The AI of an eagle or a fell beast, which can grab and drop units
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#define DEFINE_LOCOMOTORSET_NAMES
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "GiantBirdAIUpdate.h"

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
GiantBirdAIUpdateModuleData::GiantBirdAIUpdateModuleData()
{
	m_grabTossTimeTrigger = 0.0f;
	m_grabTossHeightTrigger = 0.0f;
	m_followThroughDistance = 100.0f;
	m_followThroughCheckStep = 10.0f;
	m_followThroughGradient = 1.0f;
	m_tossFX = NULL;
	m_attackLocomotorType = LOCOMOTORSET_NORMAL;
	m_returnForAmmoLocomotorType = LOCOMOTORSET_NORMAL;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void GiantBirdAIUpdateModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	AIUpdateModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "GrabTossTimeTrigger", INI::parseReal, NULL, offsetof( GiantBirdAIUpdateModuleData, m_grabTossTimeTrigger ) },
		{ "GrabTossHeightTrigger", INI::parseReal, NULL, offsetof( GiantBirdAIUpdateModuleData, m_grabTossHeightTrigger ) },
		{ "FollowThroughDistance", INI::parseReal, NULL, offsetof( GiantBirdAIUpdateModuleData, m_followThroughDistance ) },
		{ "FollowThroughCheckStep", INI::parseReal, NULL, offsetof( GiantBirdAIUpdateModuleData, m_followThroughCheckStep ) },
		{ "FollowThroughGradient", INI::parseReal, NULL, offsetof( GiantBirdAIUpdateModuleData, m_followThroughGradient ) },
		{ "TossFX", INI::parseFXList, NULL, offsetof( GiantBirdAIUpdateModuleData, m_tossFX ) },
		{ "AttackLocomotorType", INI::parseIndexList, TheLocomotorSetNames, offsetof( GiantBirdAIUpdateModuleData, m_attackLocomotorType ) },
		{ "ReturnForAmmoLocomotorType", INI::parseIndexList, TheLocomotorSetNames, offsetof( GiantBirdAIUpdateModuleData, m_returnForAmmoLocomotorType ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
GiantBirdAIUpdate::GiantBirdAIUpdate( Thing *thing, const ModuleData* moduleData ) :
	AIUpdateInterface( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
GiantBirdAIUpdate::~GiantBirdAIUpdate( void )
{
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void GiantBirdAIUpdate::crc( Xfer *xfer )
{
	AIUpdateInterface::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void GiantBirdAIUpdate::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	AIUpdateInterface::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void GiantBirdAIUpdate::loadPostProcess( void )
{
	AIUpdateInterface::loadPostProcess();
}
