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

// FILE: RubbleRiseUpdate.cpp /////////////////////////////////////////////////////////////////////
// Desc:   Lets the rubble of a building rise when the building collapses
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "GameClient/FXList.h"
#include "GameLogic/ObjectCreationList.h"
#include "RubbleRiseUpdate.h"

static const char *TheRubbleRisePhaseNames[] =		// the name is guessed
{
	"INITIAL",
	"DELAY",
	"BURST",
	"FINAL",

	NULL
};

//-------------------------------------------------------------------------------------------------
/** <phase> <names>. The name of this function is guessed. */
//-------------------------------------------------------------------------------------------------
static void parseOCL( INI *ini, void * /*instance*/, void *store, const void * /*userData*/ )
{
	std::vector<const ObjectCreationList*> *phases = (std::vector<const ObjectCreationList*> *)store;
	Int phase = INI::scanIndexList( ini->getNextToken(), TheRubbleRisePhaseNames );
	for( const char *token = ini->getNextToken(); token != NULL; token = ini->getNextTokenOrNull() )
		phases[phase].push_back( TheObjectCreationListStore->findObjectCreationList( token ) );	// could be null! this is OK!
}

//-------------------------------------------------------------------------------------------------
/** <phase> <names>. The name of this function is guessed. */
//-------------------------------------------------------------------------------------------------
static void parseFXList( INI *ini, void * /*instance*/, void *store, const void * /*userData*/ )
{
	std::vector<const FXList*> *phases = (std::vector<const FXList*> *)store;
	Int phase = INI::scanIndexList( ini->getNextToken(), TheRubbleRisePhaseNames );
	for( const char *token = ini->getNextToken(); token != NULL; token = ini->getNextTokenOrNull() )
		phases[phase].push_back( TheFXListStore->findFXList( token ) );	// could be null! this is OK!
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
RubbleRiseUpdateModuleData::RubbleRiseUpdateModuleData()
{
	m_minRubbleRiseDelay = 0;
	m_maxRubbleRiseDelay = 0;
	m_minBurstDelay = 9999;
	m_maxBurstDelay = 0;
	m_rubbleRiseDamping = 0.0f;
	m_rubbleHeight = 0.0f;
	m_maxShudder = 0.0f;
	m_bigBurstFrequency = 0;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void RubbleRiseUpdateModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	UpdateModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "MinRubbleRiseDelay", INI::parseDurationUnsignedInt, NULL, offsetof( RubbleRiseUpdateModuleData, m_minRubbleRiseDelay ) },
		{ "MaxRubbleRiseDelay", INI::parseDurationUnsignedInt, NULL, offsetof( RubbleRiseUpdateModuleData, m_maxRubbleRiseDelay ) },
		{ "MinBurstDelay", INI::parseDurationUnsignedInt, NULL, offsetof( RubbleRiseUpdateModuleData, m_minBurstDelay ) },
		{ "MaxBurstDelay", INI::parseDurationUnsignedInt, NULL, offsetof( RubbleRiseUpdateModuleData, m_maxBurstDelay ) },
		{ "RubbleRiseDamping", INI::parseReal, NULL, offsetof( RubbleRiseUpdateModuleData, m_rubbleRiseDamping ) },
		{ "RubbleHeight", INI::parseReal, NULL, offsetof( RubbleRiseUpdateModuleData, m_rubbleHeight ) },
		{ "MaxShudder", INI::parseReal, NULL, offsetof( RubbleRiseUpdateModuleData, m_maxShudder ) },
		{ "BigBurstFrequency", INI::parseInt, NULL, offsetof( RubbleRiseUpdateModuleData, m_bigBurstFrequency ) },
		{ "OCL", parseOCL, NULL, offsetof( RubbleRiseUpdateModuleData, m_ocls ) },
		{ "FXList", parseFXList, NULL, offsetof( RubbleRiseUpdateModuleData, m_fxLists ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
	p.add( DieMuxData::getFieldParse(), offsetof( RubbleRiseUpdateModuleData, m_dieMuxData ) );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
RubbleRiseUpdate::RubbleRiseUpdate( Thing *thing, const ModuleData* moduleData ) :
	UpdateModule( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
RubbleRiseUpdate::~RubbleRiseUpdate( void )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
UpdateSleepTime RubbleRiseUpdate::update()
{
	return UPDATE_SLEEP_FOREVER;
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void RubbleRiseUpdate::crc( Xfer *xfer )
{
	UpdateModule::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void RubbleRiseUpdate::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	UpdateModule::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void RubbleRiseUpdate::loadPostProcess( void )
{
	UpdateModule::loadPostProcess();
}
