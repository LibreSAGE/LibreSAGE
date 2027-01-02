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

// FILE: GlobalWeatherSystem.cpp //////////////////////////////////////////////////////////////////
// Desc:   The sounds and the lightning of a kind of weather: the blocks WeatherData of Weather.ini
//
// The block, the fields and the kinds of weather are those of the original, as are the names of
// GlobalWeatherSystem and TheGlobalWeatherSystem. The names of the structure, the values and the
// members are guessed.
// @todo The blocks are only read: there is no weather yet.
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine

#include <ini/INI.h>
#include <subsystem/SubsystemInterface.h>

///////////////////////////////////////////////////////////////////////////////////////////////////
// PRIVATE DATA ///////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

enum { NUM_WEATHER_TYPES = 5 };

static const char *TheWeatherTypeNames[] =
{
	"NONE",
	"CLOUDY",
	"RAINY",
	"CLOUDYRAINY",
	"SUNNY",
	NULL
};

struct WeatherData
{
	WeatherData() : m_hasLightning( FALSE ) { }

	AsciiString m_weatherSound;
	Bool m_hasLightning;
};

static const FieldParse theWeatherDataFieldParseTable[] =
{
	{ "WeatherSound",	INI::parseAsciiString,	NULL, offsetof( WeatherData, m_weatherSound ) },
	{ "HasLightning",	INI::parseBool,					NULL, offsetof( WeatherData, m_hasLightning ) },
	{ NULL,	NULL,	NULL, 0 }
};

static void parseWeatherData( INI *ini );

static BlockParse theWeatherDataBlocks[] =
{
	{ NULL, "WeatherData",	parseWeatherData },
	{ NULL, NULL, NULL }
};

class GlobalWeatherSystem : public SubsystemInterface
{
public:
	virtual void init( void ) { registerBlockParses( theWeatherDataBlocks ); }	///< the files are in SubsystemLegend.ini
	virtual void reset( void ) { }
	virtual void update( void ) { }

	WeatherData m_weatherData[ NUM_WEATHER_TYPES ];
};

///////////////////////////////////////////////////////////////////////////////////////////////////
// PUBLIC FUNCTIONS ///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

SubsystemInterface *TheGlobalWeatherSystem = NULL;

//-------------------------------------------------------------------------------------------------
/** Called by the GameEngine */
//-------------------------------------------------------------------------------------------------
SubsystemInterface *createGlobalWeatherSystem( void )
{
	return MSGNEW("GameEngineSubsystem") GlobalWeatherSystem;
}

///////////////////////////////////////////////////////////////////////////////////////////////////
// PRIVATE FUNCTIONS //////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
static void parseWeatherData( INI *ini )
{
	if( ini->getLoadType() == INI_LOAD_CREATE_OVERRIDES )
	{
		DEBUG_CRASH(( "Cannot define WeatherData in map.ini" ));
		throw INI_INVALID_DATA;
	}

	Int type = INI::scanIndexList( ini->getNextToken(), TheWeatherTypeNames );
	GlobalWeatherSystem *system = (GlobalWeatherSystem *)TheGlobalWeatherSystem;
	ini->initFromINI( &system->m_weatherData[ type ], theWeatherDataFieldParseTable );
}
