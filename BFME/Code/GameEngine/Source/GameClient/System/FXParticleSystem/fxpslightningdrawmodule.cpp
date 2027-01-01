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

// FILE: fxpslightningdrawmodule.cpp //////////////////////////////////////////////////////////////
// Desc:   Draws lightning
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine

#include "../FXParticleSystem.h"

#include <ini/INI.h>

namespace FXParticleSystem
{

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
LightningDrawModuleInfo::LightningDrawModuleInfo( void ) :
	m_offsetX(),
	m_offsetY(),
	m_offsetZ(),
	m_multiChance(0.0f),
	m_tileTexture(FALSE)
{
}

static const FieldParse theLightningDrawModuleInfoFieldParseTable[] =
{
	{ "OffsetX",	INI::parseGameClientRandomVariable,	NULL,	offsetof( LightningDrawModuleInfo, m_offsetX ) },
	{ "OffsetY",	INI::parseGameClientRandomVariable,	NULL,	offsetof( LightningDrawModuleInfo, m_offsetY ) },
	{ "OffsetZ",	INI::parseGameClientRandomVariable,	NULL,	offsetof( LightningDrawModuleInfo, m_offsetZ ) },
	{ "MultiChance",	INI::parseReal,	NULL,	offsetof( LightningDrawModuleInfo, m_multiChance ) },
	{ "TileTexture",	INI::parseBool,	NULL,	offsetof( LightningDrawModuleInfo, m_tileTexture ) },
	{ NULL,	NULL,	NULL,	0 }
};

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void LightningDrawModuleTemplate::parse( INI *ini )
{
	ini->initFromINI( static_cast<LightningDrawModuleInfo *>( this ), theLightningDrawModuleInfoFieldParseTable );
}

} // namespace FXParticleSystem
