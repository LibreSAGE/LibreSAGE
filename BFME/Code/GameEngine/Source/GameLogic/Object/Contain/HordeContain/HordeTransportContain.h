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

// FILE: HordeTransportContain.h //////////////////////////////////////////////////////////////////
// Desc:   Transports hordes
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _HORDETRANSPORTCONTAIN_H_
#define _HORDETRANSPORTCONTAIN_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "GameLogic/Module/TransportContain.h"

//-------------------------------------------------------------------------------------------------
/** @todo only read: it behaves like a TransportContain, hordes are not handled */
//-------------------------------------------------------------------------------------------------
class HordeTransportContain : public TransportContain
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( HordeTransportContain, "HordeTransportContain" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( HordeTransportContain, TransportContainModuleData )

public:

	HordeTransportContain( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration
};

#endif // _HORDETRANSPORTCONTAIN_H_
