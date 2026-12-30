/*
**	Command & Conquer Generals(tm)
**	Command & Conquer Generals Zero Hour(tm)
**	The Battle for Middle-earth(tm)
**	Copyright 2025 Electronic Arts Inc.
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

// FILE: SubsystemLegend.cpp //////////////////////////////////////////////////////////////////////
// Desc:   Which files each subsystem loads when it starts, see SubsystemLegend.h.
///////////////////////////////////////////////////////////////////////////////////////////////////

#include <stddef.h>

#include "Lib/BaseType.h"
#include "Common/STLTypedefs.h"
#include "Common/Debug.h"
#include "Common/Errors.h"

#include "SubsystemLegend.h"

SubsystemLegend *TheSubsystemLegend = NULL;

/// the names of SubsystemLoaderType
static const char *const theSubsystemLoaderNames[SUBSYSTEM_LOADER_COUNT + 1] =
{
	"INI",
	"STR",
	NULL
};

static const FieldParse theSubsystemDirectiveFields[] =
{
	{ "InitFile",					INI::parseAsciiStringVectorAppend,	NULL,											offsetof( SubsystemDirective, m_initFiles ) },
	{ "InitPath",					INI::parseAsciiStringVectorAppend,	NULL,											offsetof( SubsystemDirective, m_initPaths ) },
	{ "Extension",				INI::parseAsciiStringVectorAppend,	NULL,											offsetof( SubsystemDirective, m_extensions ) },
	{ "Loader",						INI::parseIndexList,								theSubsystemLoaderNames,	offsetof( SubsystemDirective, m_loader ) },
	{ "InitFileDebug",		INI::parseAsciiStringVectorAppend,	NULL,											offsetof( SubsystemDirective, m_debugInitFiles ) },
	{ "ExcludePathDebug",	INI::parseAsciiStringVectorAppend,	NULL,											offsetof( SubsystemDirective, m_debugExcludePaths ) },
	{ NULL,								NULL,																NULL,											0 }
};

//-------------------------------------------------------------------------------------------------
/** The INI block LoadSubsystem. Without a legend, as in Generals and Zero Hour, it is as unknown as
	* before */
//-------------------------------------------------------------------------------------------------
static void parseLoadSubsystem( INI *ini )
{
	if( TheSubsystemLegend == NULL )
	{
		DEBUG_CRASH(( "LoadSubsystem without TheSubsystemLegend\n" ));
		throw INI_UNKNOWN_TOKEN;
	}
	TheSubsystemLegend->parseSubsystemDirective( ini );
}

static BlockParse theSubsystemLegendBlocks[] =
{
	{ NULL, "LoadSubsystem", parseLoadSubsystem },
	{ NULL, NULL, NULL }
};

/// Adds the block before main(), as in The Battle for Middle-earth.
static struct SubsystemLegendBlocks
{
	SubsystemLegendBlocks() { registerBlockParses( theSubsystemLegendBlocks ); }
} theSubsystemLegendBlocksRegistration;

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
SubsystemLegend::SubsystemLegend() : m_hasExcludedPaths(FALSE)
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
SubsystemLegend::~SubsystemLegend()
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void SubsystemLegend::init()
{
	DEBUG_ASSERTCRASH( m_directives.empty(), ("SubsystemLegend::init was init-ed with directives already cached.\n") );
	m_directives.clear();
	m_hasExcludedPaths = FALSE;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void SubsystemLegend::reset()
{
	m_directives.clear();
	m_hasExcludedPaths = FALSE;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
const SubsystemDirective *SubsystemLegend::getSubsystemDirective( const AsciiString& name ) const
{
	for( std::list<SubsystemDirective>::const_iterator it = m_directives.begin(); it != m_directives.end(); ++it )
	{
		if( it->m_name.compare( name ) == 0 )
			return &(*it);
	}
	return NULL;
}

//-------------------------------------------------------------------------------------------------
/** If a name is there twice, the first block counts */
//-------------------------------------------------------------------------------------------------
void SubsystemLegend::parseSubsystemDirective( INI *ini )
{
	SubsystemDirective directive;
	directive.m_name = ini->getNextToken();
	DEBUG_ASSERTCRASH( getSubsystemDirective( directive.m_name ) == NULL,
										 ("Duplicate Subsystem Directives defined in SubsystemLegend: '%s'\n", directive.m_name.str()) );

	ini->initFromINI( &directive, theSubsystemDirectiveFields );

	if( !directive.m_debugExcludePaths.empty() )
		m_hasExcludedPaths = TRUE;
	m_directives.push_back( directive );
}
