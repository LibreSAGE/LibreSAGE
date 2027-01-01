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

// FILE: fxpsemittercylindervelocitymodule.cpp ////////////////////////////////////////////////////
// Desc:   Particles start from an axis
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine

#include "../FXParticleSystem.h"

#include <ini/INI.h>

namespace FXParticleSystem
{

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
CylindricalEmissionVelocityInfo::CylindricalEmissionVelocityInfo( void ) :
	m_radial(),
	m_normal()
{
}

static const FieldParse theCylindricalEmissionVelocityInfoFieldParseTable[] =
{
	{ "Radial",	INI::parseGameClientRandomVariable,	NULL,	offsetof( CylindricalEmissionVelocityInfo, m_radial ) },
	{ "Normal",	INI::parseGameClientRandomVariable,	NULL,	offsetof( CylindricalEmissionVelocityInfo, m_normal ) },
	{ NULL,	NULL,	NULL,	0 }
};

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void CylindricalEmissionVelocityModuleTemplate::parse( INI *ini )
{
	ini->initFromINI( static_cast<CylindricalEmissionVelocityInfo *>( this ), theCylindricalEmissionVelocityInfoFieldParseTable );
}

} // namespace FXParticleSystem
