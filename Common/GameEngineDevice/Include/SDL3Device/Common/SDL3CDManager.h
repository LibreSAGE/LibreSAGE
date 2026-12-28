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

// SDL3CDManager.h ////////////////////////////////////////////////////////////
// The CD drives for SDL3, which has no CD API: there are none, so the game never looks for
// its music on a CD (as with Win32CDManager on a PC without a drive).
///////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef __SDL3CDMANAGER_H
#define __SDL3CDMANAGER_H

#include "Common/CDManager.h"

class SDL3CDDrive : public CDDrive
{
public:
	SDL3CDDrive();
	virtual ~SDL3CDDrive();

	virtual void refreshInfo( void );		///< Update drive with least
};

class SDL3CDManager : public CDManager
{
public:
	SDL3CDManager();
	virtual ~SDL3CDManager();

	// sub system operations
	virtual void init( void );
	virtual void update( void );
	virtual void reset( void );
	virtual void refreshDrives( void );		///< Refresh drive info

protected:
	virtual CDDriveInterface* createDrive( void );
};

#endif // __SDL3CDMANAGER_H
