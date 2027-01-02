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

// FILE: EmotionTrackerUpdate.cpp /////////////////////////////////////////////////////////////////
// Desc:   Gives an object emotions, such as fear of a monster or cheers for a hero
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "EmotionTrackerUpdate.h"

//-------------------------------------------------------------------------------------------------
/** [OVERRIDE] <emotion>. With OVERRIDE a block follows with the fields that differ.
		@todo get the other fields from the EmotionNugget block with this name, which is not read yet. The name of this function is guessed. */
//-------------------------------------------------------------------------------------------------
static void parseAddEmotion( INI *ini, void * /*instance*/, void *store, const void * /*userData*/ )
{
	const char *token = ini->getNextToken();
	Bool isOverride = stricmp( token, "OVERRIDE" ) == 0;
	if( isOverride )
		token = ini->getNextToken();

	EmotionNugget nugget;
	nugget.m_name = token;
	if( isOverride )
		ini->initFromINI( &nugget, EmotionNugget::getFieldParse() );
	((std::vector<EmotionNugget> *)store)->push_back( nugget );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
EmotionTrackerUpdateModuleData::EmotionTrackerUpdateModuleData()
{
	m_tauntAndPointDistance = 0.0f;
	m_tauntAndPointUpdateDelay = 0;
	m_heroScanDistance = 0.0f;
	m_fearScanDistance = 0.0f;
	m_quarrelProbability = 0.0f;
	m_ignoreVeterancy = FALSE;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void EmotionTrackerUpdateModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	UpdateModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "TauntAndPointDistance", INI::parseReal, NULL, offsetof( EmotionTrackerUpdateModuleData, m_tauntAndPointDistance ) },
		{ "TauntAndPointUpdateDelay", INI::parseDurationUnsignedInt, NULL, offsetof( EmotionTrackerUpdateModuleData, m_tauntAndPointUpdateDelay ) },
		{ "TauntAndPointExcluded", INI::parseAsciiStringVector, NULL, offsetof( EmotionTrackerUpdateModuleData, m_tauntAndPointExcluded ) },
		{ "AfraidOf", INI::parseAsciiStringVector, NULL, offsetof( EmotionTrackerUpdateModuleData, m_afraidOf ) },
		{ "AlwaysAfraidOf", INI::parseAsciiStringVector, NULL, offsetof( EmotionTrackerUpdateModuleData, m_alwaysAfraidOf ) },
		{ "PointAt", INI::parseAsciiStringVector, NULL, offsetof( EmotionTrackerUpdateModuleData, m_pointAt ) },
		{ "HeroScanDistance", INI::parseReal, NULL, offsetof( EmotionTrackerUpdateModuleData, m_heroScanDistance ) },
		{ "FearScanDistance", INI::parseReal, NULL, offsetof( EmotionTrackerUpdateModuleData, m_fearScanDistance ) },
		{ "QuarrelProbability", INI::parsePercentToReal, NULL, offsetof( EmotionTrackerUpdateModuleData, m_quarrelProbability ) },
		{ "IgnoreVeterancy", INI::parseBool, NULL, offsetof( EmotionTrackerUpdateModuleData, m_ignoreVeterancy ) },
		{ "AddEmotion", parseAddEmotion, NULL, offsetof( EmotionTrackerUpdateModuleData, m_emotions ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
EmotionTrackerUpdate::EmotionTrackerUpdate( Thing *thing, const ModuleData* moduleData ) :
	UpdateModule( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
EmotionTrackerUpdate::~EmotionTrackerUpdate( void )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
UpdateSleepTime EmotionTrackerUpdate::update()
{
	return UPDATE_SLEEP_FOREVER;
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void EmotionTrackerUpdate::crc( Xfer *xfer )
{
	UpdateModule::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void EmotionTrackerUpdate::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	UpdateModule::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void EmotionTrackerUpdate::loadPostProcess( void )
{
	UpdateModule::loadPostProcess();
}
