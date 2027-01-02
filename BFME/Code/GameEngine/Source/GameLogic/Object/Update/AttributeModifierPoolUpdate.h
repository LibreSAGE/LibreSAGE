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

// FILE: AttributeModifierPoolUpdate.h ////////////////////////////////////////////////////////////
// Desc:   Presumably keeps the attribute modifiers of an object
//         The name of the module comes from the original, that of this file is guessed.
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _ATTRIBUTEMODIFIERPOOLUPDATE_H_
#define _ATTRIBUTEMODIFIERPOOLUPDATE_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "GameLogic/Module/UpdateModule.h"

//-------------------------------------------------------------------------------------------------
/** @todo does nothing yet */
//-------------------------------------------------------------------------------------------------
class AttributeModifierPoolUpdate : public UpdateModule
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( AttributeModifierPoolUpdate, "AttributeModifierPoolUpdate" )
	MAKE_STANDARD_MODULE_MACRO( AttributeModifierPoolUpdate )

public:

	AttributeModifierPoolUpdate( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration

	virtual UpdateSleepTime update();
};

#endif // _ATTRIBUTEMODIFIERPOOLUPDATE_H_
