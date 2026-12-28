/*
**	Command & Conquer Generals(tm)
**	Command & Conquer Generals Zero Hour(tm)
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

// SDL3CDManager.cpp //////////////////////////////////////////////////////////
// The CD drives for SDL3, which has no CD API: there are none, so the game never looks for
// its music on a CD (as with Win32CDManager on a PC without a drive).
///////////////////////////////////////////////////////////////////////////////

#include "Common/GameMemory.h"
#include "SDL3Device/Common/SDL3CDManager.h"

CDManagerInterface* CreateCDManager( void )
{
	return NEW SDL3CDManager;
}

SDL3CDDrive::SDL3CDDrive()
{
}

SDL3CDDrive::~SDL3CDDrive()
{
}

void SDL3CDDrive::refreshInfo( void )
{
	m_diskName.clear();
	m_disk = CD::NO_DISK;
}

SDL3CDManager::SDL3CDManager()
{
}

SDL3CDManager::~SDL3CDManager()
{
}

void SDL3CDManager::init( void )
{
	CDManager::init();	// init base classes
	destroyAllDrives();
}

void SDL3CDManager::update( void )
{
	CDManager::update();
}

void SDL3CDManager::reset( void )
{
	CDManager::reset();
}

CDDriveInterface* SDL3CDManager::createDrive( void )
{
	return NEW SDL3CDDrive;
}

void SDL3CDManager::refreshDrives( void )
{
	CDManager::refreshDrives();
}
