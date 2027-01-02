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

// FILE: PartTheHeavensUpdate.cpp /////////////////////////////////////////////////////////////////
// Desc:   Lets a beam of light break through the clouds
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "PartTheHeavensUpdate.h"

static const char *TheFCurvePaddingNames[] =		// the name is guessed
{
	"HOLD",
	"EXTRAPOLATE",
	"CYCLE",
	"CYCLE_OFFSET",
	"MIRROR",

	NULL
};

//-------------------------------------------------------------------------------------------------
/** T:100 V:360 I:0 O:0. I and O are optional. The name of this function is guessed. */
//-------------------------------------------------------------------------------------------------
static void parseFCurveKey( INI *ini, void * /*instance*/, void *store, const void * /*userData*/ )
{
	FCurveKey key;
	key.m_time = INI::scanReal( ini->getNextSubToken( "T" ) );
	key.m_value = INI::scanReal( ini->getNextSubToken( "V" ) );
	key.m_in = 0.0f;
	key.m_out = 0.0f;
	for( const char *token = ini->getNextTokenOrNull( ini->getSepsColon() ); token; token = ini->getNextTokenOrNull( ini->getSepsColon() ) )
	{
		AsciiString name = token;
		if( name.compareNoCase( "I" ) == 0 )
			key.m_in = INI::scanReal( ini->getNextToken( ini->getSepsColon() ) );
		else if( name.compareNoCase( "O" ) == 0 )
			key.m_out = INI::scanReal( ini->getNextToken( ini->getSepsColon() ) );
		else
		{
			DEBUG_CRASH(( "[LINE: %d - FILE: '%s'] Unknown name '%s'\n", ini->getLineNum(), ini->getFilename().str(), name.str() ));
			throw INI_INVALID_DATA;
		}
	}
	((std::vector<FCurveKey> *)store)->push_back( key );
}

//-------------------------------------------------------------------------------------------------
/** A number, or FCurve and a block with its keys. The name of this function is guessed. */
//-------------------------------------------------------------------------------------------------
static void parseFCurve( INI *ini, void * /*instance*/, void *store, const void * /*userData*/ )
{
	static const FieldParse fieldParse[] =
	{
		{ "InPadding", INI::parseIndexList, TheFCurvePaddingNames, offsetof( FCurve, m_inPadding ) },
		{ "OutPadding", INI::parseIndexList, TheFCurvePaddingNames, offsetof( FCurve, m_outPadding ) },
		{ "Key", parseFCurveKey, NULL, offsetof( FCurve, m_keys ) },
		{ 0, 0, 0, 0 }
	};

	FCurve *curve = (FCurve *)store;
	*curve = FCurve();

	const char *token = ini->getNextToken();
	if( stricmp( token, "FCurve" ) == 0 )
	{
		ini->initFromINI( curve, fieldParse );
		return;
	}

	FCurveKey key;
	key.m_time = 0.0f;
	key.m_value = INI::scanReal( token );
	key.m_in = 0.0f;
	key.m_out = 0.0f;
	curve->m_keys.push_back( key );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
PartTheHeavensUpdateModuleData::PartTheHeavensUpdateModuleData()
{
	m_color = 0;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void PartTheHeavensUpdateModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	UpdateModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "Texture", INI::parseAsciiString, NULL, offsetof( PartTheHeavensUpdateModuleData, m_texture ) },
		{ "Color", INI::parseColorInt, NULL, offsetof( PartTheHeavensUpdateModuleData, m_color ) },
		{ "Radius", parseFCurve, NULL, offsetof( PartTheHeavensUpdateModuleData, m_radius ) },
		{ "Opacity", parseFCurve, NULL, offsetof( PartTheHeavensUpdateModuleData, m_opacity ) },
		{ "Angle", parseFCurve, NULL, offsetof( PartTheHeavensUpdateModuleData, m_angle ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
PartTheHeavensUpdate::PartTheHeavensUpdate( Thing *thing, const ModuleData* moduleData ) :
	UpdateModule( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
PartTheHeavensUpdate::~PartTheHeavensUpdate( void )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
UpdateSleepTime PartTheHeavensUpdate::update()
{
	return UPDATE_SLEEP_FOREVER;
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void PartTheHeavensUpdate::crc( Xfer *xfer )
{
	UpdateModule::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void PartTheHeavensUpdate::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	UpdateModule::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void PartTheHeavensUpdate::loadPostProcess( void )
{
	UpdateModule::loadPostProcess();
}
