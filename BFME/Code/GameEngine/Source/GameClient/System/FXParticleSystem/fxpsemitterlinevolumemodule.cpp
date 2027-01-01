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

// FILE: fxpsemitterlinevolumemodule.cpp //////////////////////////////////////////////////////////
// Desc:   Particles start on a line
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine

#include "../FXParticleSystem.h"

#include <ini/INI.h>

namespace FXParticleSystem
{

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
LineEmissionVolumeInfo::LineEmissionVolumeInfo( void )
{
	m_startPoint.zero();
	m_endPoint.zero();
}

static const FieldParse theLineEmissionVolumeInfoFieldParseTable[] =
{
	{ "IsHollow",	INI::parseBool,	NULL,	offsetof( LineEmissionVolumeInfo, m_isHollow ) },
	{ "StartPoint",	INI::parseCoord3D,	NULL,	offsetof( LineEmissionVolumeInfo, m_startPoint ) },
	{ "EndPoint",	INI::parseCoord3D,	NULL,	offsetof( LineEmissionVolumeInfo, m_endPoint ) },
	{ NULL,	NULL,	NULL,	0 }
};

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void LineEmissionVolumeModuleTemplate::parse( INI *ini )
{
	ini->initFromINI( static_cast<LineEmissionVolumeInfo *>( this ), theLineEmissionVolumeInfoFieldParseTable );
}

} // namespace FXParticleSystem
