/*
**	Command & Conquer Generals(tm)
**	Command & Conquer Generals Zero Hour(tm)
**	Copyright 2025 Electronic Arts Inc.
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

////////////////////////////////////////////////////////////////////////////////
//																																						//
//  (c) 2001-2003 Electronic Arts Inc.																				//
//																																						//
////////////////////////////////////////////////////////////////////////////////

// FILE: SubsystemInterface.cpp 
// ----------------------------------------------------------------------------
#include "Lib/BaseType.h"
#include "Common/STLTypedefs.h"
#include "Common/Debug.h"
#include "Common/Errors.h"

#include "SubsystemInterface.h"
#include "SubsystemLegend.h"
#include "Common/Xfer.h"

#ifdef _INTERNAL
// for occasional debugging...
//#pragma optimize("", off)
//#pragma MESSAGE("************************************** WARNING, optimization disabled for debugging purposes")
#endif

//-----------------------------------------------------------------------------
SubsystemInterfaceList* TheSubsystemList = NULL;

//-----------------------------------------------------------------------------
SubsystemInterface::SubsystemInterface()
{
}

//-----------------------------------------------------------------------------
SubsystemInterface::~SubsystemInterface()
{
}

//-----------------------------------------------------------------------------
Bool SubsystemInterface::loadFilesFromLegend()
{
	if (TheSubsystemLegend == NULL)
		return FALSE;

	const SubsystemDirective *directive = TheSubsystemLegend->getSubsystemDirective(m_name);
	if (directive == NULL)
		return FALSE;

	Bool loaded = FALSE;
	Xfer *pXfer = TheSubsystemList ? TheSubsystemList->getXfer() : NULL;
	const std::vector<AsciiString> *excludePaths = NULL;
#if defined(_DEBUG) || defined(_INTERNAL)
	excludePaths = &directive->m_debugExcludePaths;
#endif

	INI ini;
	std::vector<AsciiString>::const_iterator it;
	for (it = directive->m_initFiles.begin(); it != directive->m_initFiles.end(); ++it)
	{
		ini.load(*it, INI_LOAD_OVERWRITE, pXfer);
		loaded = TRUE;
	}
	for (it = directive->m_initPaths.begin(); it != directive->m_initPaths.end(); ++it)
	{
		ini.loadDirectory(*it, TRUE, INI_LOAD_OVERWRITE, pXfer, excludePaths);
		loaded = TRUE;
	}
#if defined(_DEBUG) || defined(_INTERNAL)
	// not part of the checksum
	for (it = directive->m_debugInitFiles.begin(); it != directive->m_debugInitFiles.end(); ++it)
	{
		ini.load(*it, INI_LOAD_OVERWRITE, NULL);
		loaded = TRUE;
	}
#endif
	return loaded;
}

//-----------------------------------------------------------------------------
SubsystemInterfaceList::SubsystemInterfaceList() : m_xfer(NULL)
{
}

//-----------------------------------------------------------------------------
SubsystemInterfaceList::~SubsystemInterfaceList()
{
	DEBUG_ASSERTCRASH(m_subsystems.empty(), ("not empty"));
	shutdownAll();
}

//-----------------------------------------------------------------------------
void SubsystemInterfaceList::initSubsystem(SubsystemInterface* sys, const char* path1, const char* path2, const char* dirpath, Xfer *pXfer, AsciiString name)
{
	sys->setName(name);
	sys->init();

	if (!sys->loadFilesFromLegend())
	{
		INI ini;
		if (path1)
			ini.load(path1, INI_LOAD_OVERWRITE, pXfer );
		if (path2)
			ini.load(path2, INI_LOAD_OVERWRITE, pXfer );
		if (dirpath)
			ini.loadDirectory(dirpath, TRUE, INI_LOAD_OVERWRITE, pXfer );
	}

	m_subsystems.push_back(sys);
}

//-----------------------------------------------------------------------------
void SubsystemInterfaceList::postProcessLoadAll()
{
	for (SubsystemList::iterator it = m_subsystems.begin(); it != m_subsystems.end(); ++it)
	{
		(*it)->postProcessLoad();
	}
}

//-----------------------------------------------------------------------------
void SubsystemInterfaceList::resetAll()
{
//	for (SubsystemList::iterator it = m_subsystems.begin(); it != m_subsystems.end(); ++it)
	for (SubsystemList::reverse_iterator it = m_subsystems.rbegin(); it != m_subsystems.rend(); ++it)
	{
		(*it)->reset();
	}
}

//-----------------------------------------------------------------------------
void SubsystemInterfaceList::shutdownAll()
{
	// must go in reverse order!
	for (SubsystemList::reverse_iterator it = m_subsystems.rbegin(); it != m_subsystems.rend(); ++it)
	{
		SubsystemInterface* sys = *it;
		delete sys;
	}
	m_subsystems.clear();
	m_xfer = NULL;
}
