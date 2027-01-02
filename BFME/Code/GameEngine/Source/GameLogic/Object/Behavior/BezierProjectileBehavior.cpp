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

// FILE: BezierProjectileBehavior.cpp /////////////////////////////////////////////////////////////
// Desc:   A projectile that flies along a curve and may bounce
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "Common/Xfer.h"
#include "BezierProjectileBehavior.h"

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
BezierProjectileBehaviorModuleData::BezierProjectileBehaviorModuleData()
{
	m_tumbleRandomly = FALSE;
	m_detonateCallsKill = FALSE;
	m_orientToFlightPath = TRUE;
	m_firstHeight = 0.0f;
	m_secondHeight = 0.0f;
	m_firstPercentIndent = 0.0f;
	m_secondPercentIndent = 0.0f;
	m_firstPercentHeight = 0.0f;
	m_secondPercentHeight = 0.0f;
	m_crushStyle = FALSE;
	m_dieOnImpact = FALSE;
	m_finalStuckTime = 0;
	m_preLandingStateTime = 0;
	m_preLandingEmotionRadius = 0.0f;
	m_bounceCount = 0;
	m_bounceDistance = 0.0f;
	m_bounceFirstHeight = 0.0f;
	m_bounceSecondHeight = 0.0f;
	m_bounceFirstPercentIndent = 0.0f;
	m_bounceSecondPercentIndent = 0.0f;
	m_garrisonHitKillCount = 0;
	m_garrisonHitKillFX = NULL;
	m_groundHitFX = NULL;
	m_groundBounceFX = NULL;
	m_groundHitWeapon = NULL;
	m_groundBounceWeapon = NULL;
	m_flightPathAdjustDistPerFrame = 0.0f;
	m_ignoreTerrainHeight = FALSE;
	m_curveFlattenMinDist = 0.0f;
	m_invisibleFrames = 0;
	m_fadeInTime = 0;
	m_preLandingEmotion = EMOTION_NONE;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
void BezierProjectileBehaviorModuleData::buildFieldParse( MultiIniFieldParse& p )
{
	UpdateModuleData::buildFieldParse( p );

	static const FieldParse dataFieldParse[] =
	{
		{ "TumbleRandomly", INI::parseBool, NULL, offsetof( BezierProjectileBehaviorModuleData, m_tumbleRandomly ) },
		{ "DetonateCallsKill", INI::parseBool, NULL, offsetof( BezierProjectileBehaviorModuleData, m_detonateCallsKill ) },
		{ "OrientToFlightPath", INI::parseBool, NULL, offsetof( BezierProjectileBehaviorModuleData, m_orientToFlightPath ) },
		{ "FirstHeight", INI::parseReal, NULL, offsetof( BezierProjectileBehaviorModuleData, m_firstHeight ) },
		{ "SecondHeight", INI::parseReal, NULL, offsetof( BezierProjectileBehaviorModuleData, m_secondHeight ) },
		{ "FirstPercentIndent", INI::parsePercentToReal, NULL, offsetof( BezierProjectileBehaviorModuleData, m_firstPercentIndent ) },
		{ "SecondPercentIndent", INI::parsePercentToReal, NULL, offsetof( BezierProjectileBehaviorModuleData, m_secondPercentIndent ) },
		{ "FirstPercentHeight", INI::parsePercentToReal, NULL, offsetof( BezierProjectileBehaviorModuleData, m_firstPercentHeight ) },
		{ "SecondPercentHeight", INI::parsePercentToReal, NULL, offsetof( BezierProjectileBehaviorModuleData, m_secondPercentHeight ) },
		{ "CrushStyle", INI::parseBool, NULL, offsetof( BezierProjectileBehaviorModuleData, m_crushStyle ) },
		{ "DieOnImpact", INI::parseBool, NULL, offsetof( BezierProjectileBehaviorModuleData, m_dieOnImpact ) },
		{ "FinalStuckTime", INI::parseDurationUnsignedInt, NULL, offsetof( BezierProjectileBehaviorModuleData, m_finalStuckTime ) },
		{ "PreLandingStateTime", INI::parseDurationUnsignedInt, NULL, offsetof( BezierProjectileBehaviorModuleData, m_preLandingStateTime ) },
		{ "PreLandingEmotionRadius", INI::parseReal, NULL, offsetof( BezierProjectileBehaviorModuleData, m_preLandingEmotionRadius ) },
		{ "BounceCount", INI::parseInt, NULL, offsetof( BezierProjectileBehaviorModuleData, m_bounceCount ) },
		{ "BounceDistance", INI::parseReal, NULL, offsetof( BezierProjectileBehaviorModuleData, m_bounceDistance ) },
		{ "BounceFirstHeight", INI::parseReal, NULL, offsetof( BezierProjectileBehaviorModuleData, m_bounceFirstHeight ) },
		{ "BounceSecondHeight", INI::parseReal, NULL, offsetof( BezierProjectileBehaviorModuleData, m_bounceSecondHeight ) },
		{ "BounceFirstPercentIndent", INI::parsePercentToReal, NULL, offsetof( BezierProjectileBehaviorModuleData, m_bounceFirstPercentIndent ) },
		{ "BounceSecondPercentIndent", INI::parsePercentToReal, NULL, offsetof( BezierProjectileBehaviorModuleData, m_bounceSecondPercentIndent ) },
		{ "GarrisonHitKillRequiredKindOf", KindOfMaskType::parseFromINI, NULL, offsetof( BezierProjectileBehaviorModuleData, m_garrisonHitKillRequiredKindOf ) },
		{ "GarrisonHitKillForbiddenKindOf", KindOfMaskType::parseFromINI, NULL, offsetof( BezierProjectileBehaviorModuleData, m_garrisonHitKillForbiddenKindOf ) },
		{ "GarrisonHitKillCount", INI::parseUnsignedInt, NULL, offsetof( BezierProjectileBehaviorModuleData, m_garrisonHitKillCount ) },
		{ "GarrisonHitKillFX", INI::parseFXList, NULL, offsetof( BezierProjectileBehaviorModuleData, m_garrisonHitKillFX ) },
		{ "GroundHitFX", INI::parseFXList, NULL, offsetof( BezierProjectileBehaviorModuleData, m_groundHitFX ) },
		{ "GroundBounceFX", INI::parseFXList, NULL, offsetof( BezierProjectileBehaviorModuleData, m_groundBounceFX ) },
		{ "GroundHitWeapon", INI::parseWeaponTemplate, NULL, offsetof( BezierProjectileBehaviorModuleData, m_groundHitWeapon ) },
		{ "GroundBounceWeapon", INI::parseWeaponTemplate, NULL, offsetof( BezierProjectileBehaviorModuleData, m_groundBounceWeapon ) },
		{ "FlightPathAdjustDistPerSecond", INI::parseVelocityReal, NULL, offsetof( BezierProjectileBehaviorModuleData, m_flightPathAdjustDistPerFrame ) },
		{ "IgnoreTerrainHeight", INI::parseBool, NULL, offsetof( BezierProjectileBehaviorModuleData, m_ignoreTerrainHeight ) },
		{ "CurveFlattenMinDist", INI::parseReal, NULL, offsetof( BezierProjectileBehaviorModuleData, m_curveFlattenMinDist ) },
		{ "InvisibleFrames", INI::parseUnsignedInt, NULL, offsetof( BezierProjectileBehaviorModuleData, m_invisibleFrames ) },
		{ "FadeInTime", INI::parseUnsignedInt, NULL, offsetof( BezierProjectileBehaviorModuleData, m_fadeInTime ) },
		{ "PreLandingEmotion", EmotionNugget::parseEmotionType, NULL, offsetof( BezierProjectileBehaviorModuleData, m_preLandingEmotion ) },
		{ 0, 0, 0, 0 }
	};
	p.add( dataFieldParse );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
BezierProjectileBehavior::BezierProjectileBehavior( Thing *thing, const ModuleData* moduleData ) :
	UpdateModule( thing, moduleData )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
BezierProjectileBehavior::~BezierProjectileBehavior( void )
{
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
UpdateSleepTime BezierProjectileBehavior::update()
{
	return UPDATE_SLEEP_FOREVER;
}

//-------------------------------------------------------------------------------------------------
/** CRC */
//-------------------------------------------------------------------------------------------------
void BezierProjectileBehavior::crc( Xfer *xfer )
{
	UpdateModule::crc( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Xfer method
	* Version Info:
	* 1: Initial version */
//-------------------------------------------------------------------------------------------------
void BezierProjectileBehavior::xfer( Xfer *xfer )
{
	XferVersion currentVersion = 1;
	XferVersion version = currentVersion;
	xfer->xferVersion( &version, currentVersion );

	UpdateModule::xfer( xfer );
}

//-------------------------------------------------------------------------------------------------
/** Load post process */
//-------------------------------------------------------------------------------------------------
void BezierProjectileBehavior::loadPostProcess( void )
{
	UpdateModule::loadPostProcess();
}
