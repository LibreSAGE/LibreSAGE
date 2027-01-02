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

// FILE: ExperienceLevelCreate.cpp ////////////////////////////////////////////////////////////////
// Desc:   Lets an object start with an experience level, such as the heroes in multiplayer
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "ExperienceLevelCreate.h"

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
ExperienceLevelCreateModuleData::ExperienceLevelCreateModuleData()
{
	m_levelToGrant = -1;
	m_mpOnly = FALSE;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void ExperienceLevelCreateModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	CreateModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "LevelToGrant", INI::parseInt, NULL, offsetof( ExperienceLevelCreateModuleData, m_levelToGrant ) },
		{ "MPOnly", INI::parseBool, NULL, offsetof( ExperienceLevelCreateModuleData, m_mpOnly ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
ExperienceLevelCreate::ExperienceLevelCreate( Thing *thing, const ModuleData* moduleData ) :
	CreateModule( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
ExperienceLevelCreate::~ExperienceLevelCreate( void )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void ExperienceLevelCreate::onCreate( void )
{
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void ExperienceLevelCreate::crc( Xfer *xfer )
{
	CreateModule::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void ExperienceLevelCreate::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	CreateModule::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void ExperienceLevelCreate::loadPostProcess( void )
{
	CreateModule::loadPostProcess();
}
