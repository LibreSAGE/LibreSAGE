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

// FILE: FadeAndDieOrnamentUpdate.cpp /////////////////////////////////////////////////////////////
// Desc:   An ornament that follows an object, fades in and out and disappears
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "FadeAndDieOrnamentUpdate.h"

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
FadeEnvelope::FadeEnvelope() :
	m_initialOpacity( 1.0f ),
	m_peakOpacity( 1.0f ),
	m_sustainOpacity( 1.0f ),
	m_initialDelay( 0 ),
	m_attackTime( 1 ),
	m_decayTime( 1 ),
	m_sustainTime( 1 ),
	m_releaseTime( 1 )
{
}

//-------------------------------------------------------------------------------------------------
/** InitialOpacity = 0.0 PeakOpacity = 1.0 AttackTime = 500 ... in any order. The name of this function is guessed. */
//-------------------------------------------------------------------------------------------------
static void parseEnvelope( INI *ini, void *instance, void *store, const void * /*userData*/ )
{
	FadeEnvelope *envelope = (FadeEnvelope *)store;
	for( const char *token = ini->getNextTokenOrNull( ini->getSepsColon() ); token; token = ini->getNextTokenOrNull( ini->getSepsColon() ) )
	{
		AsciiString name = token;
		if( name == "InitialOpacity" )
			envelope->m_initialOpacity = INI::scanReal( ini->getNextToken( ini->getSepsColon() ) );
		else if( name == "PeakOpacity" )
			envelope->m_peakOpacity = INI::scanReal( ini->getNextToken( ini->getSepsColon() ) );
		else if( name == "SustainOpacity" )
			envelope->m_sustainOpacity = INI::scanReal( ini->getNextToken( ini->getSepsColon() ) );
		else if( name == "InitialDelay" )
			INI::parseDurationUnsignedInt( ini, instance, &envelope->m_initialDelay, NULL );
		else if( name == "AttackTime" )
			INI::parseDurationUnsignedInt( ini, instance, &envelope->m_attackTime, NULL );
		else if( name == "DecayTime" )
			INI::parseDurationUnsignedInt( ini, instance, &envelope->m_decayTime, NULL );
		else if( name == "SustainTime" )
			INI::parseDurationUnsignedInt( ini, instance, &envelope->m_sustainTime, NULL );
		else if( name == "ReleaseTime" )
			INI::parseDurationUnsignedInt( ini, instance, &envelope->m_releaseTime, NULL );
	}
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
FadeAndDieOrnamentUpdateModuleData::FadeAndDieOrnamentUpdateModuleData()
{
	m_followTarget = TRUE;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void FadeAndDieOrnamentUpdateModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	UpdateModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "AttachToTargetBone", INI::parseAsciiString, NULL, offsetof( FadeAndDieOrnamentUpdateModuleData, m_attachToTargetBone ) },
		{ "Envelope", parseEnvelope, NULL, offsetof( FadeAndDieOrnamentUpdateModuleData, m_envelope ) },
		{ "FollowTarget", INI::parseBool, NULL, offsetof( FadeAndDieOrnamentUpdateModuleData, m_followTarget ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
FadeAndDieOrnamentUpdate::FadeAndDieOrnamentUpdate( Thing *thing, const ModuleData* moduleData ) :
	UpdateModule( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
FadeAndDieOrnamentUpdate::~FadeAndDieOrnamentUpdate( void )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
UpdateSleepTime FadeAndDieOrnamentUpdate::update()
{
	return UPDATE_SLEEP_FOREVER;
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void FadeAndDieOrnamentUpdate::crc( Xfer *xfer )
{
	UpdateModule::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void FadeAndDieOrnamentUpdate::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	UpdateModule::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void FadeAndDieOrnamentUpdate::loadPostProcess( void )
{
	UpdateModule::loadPostProcess();
}
