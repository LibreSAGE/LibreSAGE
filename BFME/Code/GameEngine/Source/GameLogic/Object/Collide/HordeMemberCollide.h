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

// FILE: HordeMemberCollide.h /////////////////////////////////////////////////////////////////////
// Desc:   Handles the collisions of a member of a horde
//         The name of the module comes from the original, that of this file is guessed.
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _HORDEMEMBERCOLLIDE_H_
#define _HORDEMEMBERCOLLIDE_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "GameLogic/Module/CollideModule.h"

//-------------------------------------------------------------------------------------------------
/** @todo does nothing yet */
//-------------------------------------------------------------------------------------------------
class HordeMemberCollide : public CollideModule
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( HordeMemberCollide, "HordeMemberCollide" )
	MAKE_STANDARD_MODULE_MACRO( HordeMemberCollide )

public:

	HordeMemberCollide( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration

	virtual void onCollide( Object *other, const Coord3D *loc, const Coord3D *normal );
};

#endif // _HORDEMEMBERCOLLIDE_H_
