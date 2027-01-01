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

// FILE: fxpswindmodule.cpp ///////////////////////////////////////////////////////////////////////
// Desc:   The wind that moves particles
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine

#include "../FXParticleSystem.h"

#include <ini/INI.h>

namespace FXParticleSystem
{

static const char *const WindMotionTypeNames[] =
{
	"NONE", "Unused", "PingPong", "Circular", NULL
};

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
WindModuleInfo::WindModuleInfo( void ) :
	m_windMotion(WIND_MOTION_NOT_USED),
	m_windStrength(2.0f),
	m_windFullStrengthDist(75.0f),
	m_windZeroStrengthDist(200.0f),
	m_windAngleChangeMin(0.15f),
	m_windAngleChangeMax(0.45f),
	m_windPingPongStartAngleMin(0.0f),
	m_windPingPongStartAngleMax(PI / 4.0f),
	m_windPingPongEndAngleMin(TWO_PI - (PI / 4.0f)),
	m_windPingPongEndAngleMax(TWO_PI),
	m_turbulenceAmplitude(0.0f),
	m_turbulenceFrequency(0.0f)
{
}

static const FieldParse theWindModuleInfoFieldParseTable[] =
{
	{ "WindMotion",	INI::parseIndexList,	WindMotionTypeNames,	offsetof( WindModuleInfo, m_windMotion ) },
	{ "WindStrength",	INI::parseReal,	NULL,	offsetof( WindModuleInfo, m_windStrength ) },
	{ "WindFullStrengthDist",	INI::parseReal,	NULL,	offsetof( WindModuleInfo, m_windFullStrengthDist ) },
	{ "WindZeroStrengthDist",	INI::parseReal,	NULL,	offsetof( WindModuleInfo, m_windZeroStrengthDist ) },
	{ "WindAngleChangeMin",	INI::parseReal,	NULL,	offsetof( WindModuleInfo, m_windAngleChangeMin ) },
	{ "WindAngleChangeMax",	INI::parseReal,	NULL,	offsetof( WindModuleInfo, m_windAngleChangeMax ) },
	{ "WindPingPongStartAngleMin",	INI::parseReal,	NULL,	offsetof( WindModuleInfo, m_windPingPongStartAngleMin ) },
	{ "WindPingPongStartAngleMax",	INI::parseReal,	NULL,	offsetof( WindModuleInfo, m_windPingPongStartAngleMax ) },
	{ "WindPingPongEndAngleMin",	INI::parseReal,	NULL,	offsetof( WindModuleInfo, m_windPingPongEndAngleMin ) },
	{ "WindPingPongEndAngleMax",	INI::parseReal,	NULL,	offsetof( WindModuleInfo, m_windPingPongEndAngleMax ) },
	{ "TurbulenceAmplitude",	INI::parseReal,	NULL,	offsetof( WindModuleInfo, m_turbulenceAmplitude ) },
	{ "TurbulenceFrequency",	INI::parseReal,	NULL,	offsetof( WindModuleInfo, m_turbulenceFrequency ) },
	{ NULL,	NULL,	NULL,	0 }
};

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void DefaultModuleTemplate<CAT_WIND>::parse( INI *ini )
{
	ini->initFromINI( static_cast<WindModuleInfo *>( this ), theWindModuleInfoFieldParseTable );
}

} // namespace FXParticleSystem
