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

// FILE: FXPSModuleCategory.h /////////////////////////////////////////////////////////////////////
// Desc:   The categories of the modules of a particle system
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef __FXPSMODULECATEGORY_H_
#define __FXPSMODULECATEGORY_H_

namespace FXParticleSystem
{

/// A system has at most one module of each category, but any number of events
enum ModuleCategory
{
	CAT_COLOR,
	CAT_ALPHA,
	CAT_UPDATE,
	CAT_PHYSICS,
	CAT_EMISSION_VELOCITY,
	CAT_EMISSION_VOLUME,
	CAT_DRAW,
	CAT_WIND,
	CAT_EVENT,

	CAT_COUNT
};

const char *GetName( ModuleCategory category );		///< for people: "Emission Velocity"
const char *GetKey( ModuleCategory category );		///< in the INI file: "EmissionVelocity"

} // namespace FXParticleSystem

#endif // __FXPSMODULECATEGORY_H_
