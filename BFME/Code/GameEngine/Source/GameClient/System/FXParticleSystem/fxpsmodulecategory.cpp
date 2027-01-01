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

// FILE: fxpsmodulecategory.cpp ///////////////////////////////////////////////////////////////////
// Desc:   The categories of the modules of a particle system
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine

#include "FXPSModuleCategory.h"

namespace FXParticleSystem
{

static const struct
{
	const char *m_name;
	const char *m_key;
}
theModuleCategories[ CAT_COUNT ] =
{
	{ "Color",	"Color" },
	{ "Alpha",	"Alpha" },
	{ "Update",	"Update" },
	{ "Physics",	"Physics" },
	{ "Emission Velocity",	"EmissionVelocity" },
	{ "Emission Volume",	"EmissionVolume" },
	{ "Draw",	"Draw" },
	{ "Wind",	"Wind" },
	{ "Event",	"Event" },
};

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
const char *GetName( ModuleCategory category )
{
	return theModuleCategories[ category ].m_name;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
const char *GetKey( ModuleCategory category )
{
	return theModuleCategories[ category ].m_key;
}

} // namespace FXParticleSystem
