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

// FILE: ClickReactionBehavior.cpp ////////////////////////////////////////////////////////////////
// Desc:   Lets a unit react when the player clicks it several times
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "ClickReactionBehavior.h"

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
ClickReactionBehaviorModuleData::ClickReactionBehaviorModuleData()
{
	m_clickReactionTimer = 600;
	m_reactionFrames1 = 0;
	m_reactionFrames2 = 0;
	m_reactionFrames3 = 0;
	m_reactionFrames4 = 0;
	m_reactionFrames5 = 0;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void ClickReactionBehaviorModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	UpdateModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "ClickReactionTimer", INI::parseInt, NULL, offsetof( ClickReactionBehaviorModuleData, m_clickReactionTimer ) },
		{ "ReactionFrames1", INI::parseInt, NULL, offsetof( ClickReactionBehaviorModuleData, m_reactionFrames1 ) },
		{ "ReactionFrames2", INI::parseInt, NULL, offsetof( ClickReactionBehaviorModuleData, m_reactionFrames2 ) },
		{ "ReactionFrames3", INI::parseInt, NULL, offsetof( ClickReactionBehaviorModuleData, m_reactionFrames3 ) },
		{ "ReactionFrames4", INI::parseInt, NULL, offsetof( ClickReactionBehaviorModuleData, m_reactionFrames4 ) },
		{ "ReactionFrames5", INI::parseInt, NULL, offsetof( ClickReactionBehaviorModuleData, m_reactionFrames5 ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
ClickReactionBehavior::ClickReactionBehavior( Thing *thing, const ModuleData* moduleData ) :
	UpdateModule( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
ClickReactionBehavior::~ClickReactionBehavior( void )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
UpdateSleepTime ClickReactionBehavior::update()
{
	return UPDATE_SLEEP_FOREVER;
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void ClickReactionBehavior::crc( Xfer *xfer )
{
	UpdateModule::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void ClickReactionBehavior::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	UpdateModule::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void ClickReactionBehavior::loadPostProcess( void )
{
	UpdateModule::loadPostProcess();
}
