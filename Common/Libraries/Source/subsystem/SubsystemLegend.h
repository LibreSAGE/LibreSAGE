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

// FILE: SubsystemLegend.h ////////////////////////////////////////////////////////////////////////
// Desc:   Which files each subsystem loads when it starts: Data\INI\Default\SubsystemLegend.ini of
//         The Battle for Middle-earth. Generals and Zero Hour have the paths in GameEngine::init and
//         no legend.
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef SUBSYSTEMLEGEND_H
#define SUBSYSTEMLEGEND_H

#include "SubsystemInterface.h"

//-------------------------------------------------------------------------------------------------
/** What reads the files of a subsystem. The game parses it, but loads all of them as INI files */
//-------------------------------------------------------------------------------------------------
enum SubsystemLoaderType
{
	SUBSYSTEM_LOADER_INI = 0,
	SUBSYSTEM_LOADER_STR,

	SUBSYSTEM_LOADER_COUNT  // keep this last
};

//-------------------------------------------------------------------------------------------------
/** A LoadSubsystem block */
//-------------------------------------------------------------------------------------------------
struct SubsystemDirective
{
	SubsystemDirective() : m_loader(SUBSYSTEM_LOADER_INI) {}

	AsciiString m_name;												///< the name given to initSubsystem()
	std::vector<AsciiString> m_initFiles;				///< files to load, in this order
	std::vector<AsciiString> m_initPaths;				///< then all INI files in these folders and their subfolders
	std::vector<AsciiString> m_extensions;			///< not used, as in the original
	SubsystemLoaderType m_loader;
	std::vector<AsciiString> m_debugInitFiles;	///< then these, only in Debug and Internal builds
	std::vector<AsciiString> m_debugExcludePaths;	///< subfolders of m_initPaths to leave out, only in Debug and Internal builds
};

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
class SubsystemLegend : public SubsystemInterface
{
public:

	SubsystemLegend();
	virtual ~SubsystemLegend();

	virtual void init();
	virtual void reset();
	virtual void update() {}

	/// NULL if the legend has no block with this name
	const SubsystemDirective *getSubsystemDirective( const AsciiString& name ) const;

	/// TRUE if a block has folders to leave out, so that the data is not complete in Debug and Internal builds
	Bool hasExcludedPaths() const { return m_hasExcludedPaths; }

	void parseSubsystemDirective( INI *ini );

private:

	std::list<SubsystemDirective> m_directives;
	Bool m_hasExcludedPaths;
};

extern SubsystemLegend *TheSubsystemLegend;

#endif // SUBSYSTEMLEGEND_H
