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

// FILE: xferhelp.h ///////////////////////////////////////////////////////////////////////////////
// Desc:   Xfer functions for the types of the game. The Xfer class (Xfer.h) is a library and only
//         knows plain values.
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef __XFERHELP_H_
#define __XFERHELP_H_

#include "Common/Science.h"
#include "Common/Upgrade.h"

class Xfer;
enum KindOfType ENUM_INT;

extern void xferScienceType( Xfer *xfer, ScienceType *science );
extern void xferScienceVec( Xfer *xfer, ScienceVec *scienceVec );
extern void xferKindOf( Xfer *xfer, KindOfType *kindOfData );
extern void xferUpgradeMask( Xfer *xfer, UpgradeMaskType *upgradeMaskData );
extern void xferMapName( Xfer *xfer, AsciiString *mapNameData );

#endif // __XFERHELP_H_
