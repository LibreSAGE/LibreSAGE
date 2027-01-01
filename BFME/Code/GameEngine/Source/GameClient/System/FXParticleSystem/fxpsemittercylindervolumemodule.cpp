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

// FILE: fxpsemittercylindervolumemodule.cpp //////////////////////////////////////////////////////
// Desc:   Particles start in a cylinder
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine

#include "../FXParticleSystem.h"

#include <ini/INI.h>

namespace FXParticleSystem
{

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
CylinderEmissionVolumeInfo::CylinderEmissionVolumeInfo( void ) :
	m_radius(0.0f),
	m_length(0.0f)
{
	m_offset.zero();
}

static const FieldParse theCylinderEmissionVolumeInfoFieldParseTable[] =
{
	{ "IsHollow",	INI::parseBool,	NULL,	offsetof( CylinderEmissionVolumeInfo, m_isHollow ) },
	{ "Radius",	INI::parseReal,	NULL,	offsetof( CylinderEmissionVolumeInfo, m_radius ) },
	{ "Length",	INI::parseReal,	NULL,	offsetof( CylinderEmissionVolumeInfo, m_length ) },
	{ "Offset",	INI::parseCoord3D,	NULL,	offsetof( CylinderEmissionVolumeInfo, m_offset ) },
	{ NULL,	NULL,	NULL,	0 }
};

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void CylinderEmissionVolumeModuleTemplate::parse( INI *ini )
{
	ini->initFromINI( static_cast<CylinderEmissionVolumeInfo *>( this ), theCylinderEmissionVolumeInfoFieldParseTable );
}

} // namespace FXParticleSystem
