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

// FILE: LargeGroupAudio.cpp //////////////////////////////////////////////////////////////////////
// Desc:   The sounds of large groups, as the steps or the cries of an army: LargeGroupAudio.ini
//
// The blocks, the fields, their types and order are those of the original, as is the name of
// TheLargeGroupAudio. The names of the structures and of the members are not known, and neither is
// the header that they were in. Nothing uses the values yet.
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine

#include <list>
#include <vector>

#include <ini/INI.h>
#include <subsystem/SubsystemInterface.h>

///////////////////////////////////////////////////////////////////////////////////////////////////
// PRIVATE DATA ///////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

typedef std::vector<AsciiString> NameList;

/// A sound and the keys of the units that it is for
struct LargeGroupAudioSound
{
	AsciiString m_sound;
	NameList m_keys;
};

static const FieldParse theSoundFieldParseTable[] =
{
	{ "Sound",	INI::parseAsciiString,						NULL, offsetof( LargeGroupAudioSound, m_sound ) },
	{ "Key",		INI::parseAsciiStringVectorAppend,	NULL, offsetof( LargeGroupAudioSound, m_keys ) },
	{ NULL,	NULL,	NULL, 0 }
};

struct LargeGroupAudioMap
{
	LargeGroupAudioMap();

	AsciiString m_name;
	Real m_size;
	std::list<LargeGroupAudioSound> m_sounds;
	Int m_startThreshold;
	Int m_stopThreshold;
	UnsignedShort m_handOffModeDuration;
	Real m_maximumAudioSpeed;
	Bool m_ignoreStealthedUnits;

	// The names instead of the flags: most of them are new in The Battle for Middle-earth, and
	// ModelConditionFlags and ObjectStatusMaskType do not have them yet.
	NameList m_requiredModelConditionFlags;
	NameList m_excludedModelConditionFlags;
	NameList m_requiredObjectStatusBits;
	NameList m_excludedObjectStatusBits;
};

LargeGroupAudioMap::LargeGroupAudioMap()
{
	m_size = 0.0f;
	m_startThreshold = 0;
	m_stopThreshold = 0;
	m_handOffModeDuration = 0;
	m_maximumAudioSpeed = 0.0f;
	m_ignoreStealthedUnits = FALSE;
}

static void parseSound( INI *ini, void *instance, void *store, const void *userData );

static const FieldParse theLargeGroupAudioMapFieldParseTable[] =
{
	{ "Size",													INI::parseReal,											NULL, offsetof( LargeGroupAudioMap, m_size ) },
	{ "Sound",												parseSound,													NULL, offsetof( LargeGroupAudioMap, m_sounds ) },
	{ "StartThreshold",								INI::parseInt,											NULL, offsetof( LargeGroupAudioMap, m_startThreshold ) },
	{ "StopThreshold",								INI::parseInt,											NULL, offsetof( LargeGroupAudioMap, m_stopThreshold ) },
	{ "HandOffModeDuration",					INI::parseDurationUnsignedShort,		NULL, offsetof( LargeGroupAudioMap, m_handOffModeDuration ) },
	{ "MaximumAudioSpeed",						INI::parseVelocityReal,							NULL, offsetof( LargeGroupAudioMap, m_maximumAudioSpeed ) },
	{ "RequiredModelConditionFlags",	INI::parseAsciiStringVector,				NULL, offsetof( LargeGroupAudioMap, m_requiredModelConditionFlags ) },
	{ "ExcludedModelConditionFlags",	INI::parseAsciiStringVector,				NULL, offsetof( LargeGroupAudioMap, m_excludedModelConditionFlags ) },
	{ "RequiredObjectStatusBits",			INI::parseAsciiStringVector,				NULL, offsetof( LargeGroupAudioMap, m_requiredObjectStatusBits ) },
	{ "ExcludedObjectStatusBits",			INI::parseAsciiStringVector,				NULL, offsetof( LargeGroupAudioMap, m_excludedObjectStatusBits ) },
	{ "IgnoreStealthedUnits",					INI::parseBool,											NULL, offsetof( LargeGroupAudioMap, m_ignoreStealthedUnits ) },
	{ NULL,	NULL,	NULL, 0 }
};

static void parseLargeGroupAudioMap( INI *ini );
static void parseLargeGroupAudioUnusedKnownKeys( INI *ini );

static BlockParse theLargeGroupAudioBlocks[] =
{
	{ NULL, "LargeGroupAudioMap",							parseLargeGroupAudioMap },
	{ NULL, "LargeGroupAudioUnusedKnownKeys",	parseLargeGroupAudioUnusedKnownKeys },
	{ NULL, NULL, NULL }
};

class LargeGroupAudio : public SubsystemInterface
{
public:
	virtual void init( void );
	virtual void reset( void ) { }
	virtual void update( void ) { }

	std::list<LargeGroupAudioMap> m_maps;
	NameList m_unusedKnownKeys;		///< keys of units that no map names, which is no mistake
};

static LargeGroupAudio *getLargeGroupAudio( void );

///////////////////////////////////////////////////////////////////////////////////////////////////
// PRIVATE FUNCTIONS //////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

//-------------------------------------------------------------------------------------------------
/** Sound ... End, as often as needed */
//-------------------------------------------------------------------------------------------------
static void parseSound( INI *ini, void * /*instance*/, void *store, const void * /*userData*/ )
{
	std::list<LargeGroupAudioSound> *sounds = (std::list<LargeGroupAudioSound> *)store;
	sounds->push_back( LargeGroupAudioSound() );
	ini->initFromINI( &sounds->back(), theSoundFieldParseTable );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
static void parseLargeGroupAudioMap( INI *ini )
{
	std::list<LargeGroupAudioMap>& maps = getLargeGroupAudio()->m_maps;
	maps.push_back( LargeGroupAudioMap() );
	maps.back().m_name = ini->getNextToken();
	ini->initFromINI( &maps.back(), theLargeGroupAudioMapFieldParseTable );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
static void parseLargeGroupAudioUnusedKnownKeys( INI *ini )
{
	static const FieldParse fieldParseTable[] =
	{
		{ "Key",	INI::parseAsciiStringVectorAppend,	NULL, offsetof( LargeGroupAudio, m_unusedKnownKeys ) },
		{ NULL,	NULL,	NULL, 0 }
	};
	ini->initFromINI( getLargeGroupAudio(), fieldParseTable );
}

///////////////////////////////////////////////////////////////////////////////////////////////////
// PUBLIC FUNCTIONS ///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

SubsystemInterface *TheLargeGroupAudio = NULL;

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
static LargeGroupAudio *getLargeGroupAudio( void )
{
	return (LargeGroupAudio *)TheLargeGroupAudio;
}

//-------------------------------------------------------------------------------------------------
/** Called by the GameEngine */
//-------------------------------------------------------------------------------------------------
SubsystemInterface *createLargeGroupAudio( void )
{
	return MSGNEW("GameEngineSubsystem") LargeGroupAudio;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void LargeGroupAudio::init( void )
{
	registerBlockParses( theLargeGroupAudioBlocks );

	INI ini;
	ini.load( AsciiString( "Data\\INI\\LargeGroupAudio.ini" ), INI_LOAD_OVERWRITE, NULL );
}
