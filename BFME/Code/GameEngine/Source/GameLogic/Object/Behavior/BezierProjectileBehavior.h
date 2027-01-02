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

// FILE: BezierProjectileBehavior.h ///////////////////////////////////////////////////////////////
// Desc:   A projectile that flies along a curve and may bounce
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _BEZIERPROJECTILEBEHAVIOR_H_
#define _BEZIERPROJECTILEBEHAVIOR_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "GameLogic/System/EmotionNugget.h"
#include "GameLogic/Module/UpdateModule.h"

// The names of the members are guessed.

class FXList;
class WeaponTemplate;

//-------------------------------------------------------------------------------------------------
class BezierProjectileBehaviorModuleData : public UpdateModuleData
{
public:
	Bool m_tumbleRandomly;
	Bool m_detonateCallsKill;
	Bool m_orientToFlightPath;
	Real m_firstHeight;
	Real m_secondHeight;
	Real m_firstPercentIndent;
	Real m_secondPercentIndent;
	Real m_firstPercentHeight;
	Real m_secondPercentHeight;
	Bool m_crushStyle;
	Bool m_dieOnImpact;
	UnsignedInt m_finalStuckTime;
	UnsignedInt m_preLandingStateTime;
	Real m_preLandingEmotionRadius;
	Int m_bounceCount;
	Real m_bounceDistance;
	Real m_bounceFirstHeight;
	Real m_bounceSecondHeight;
	Real m_bounceFirstPercentIndent;
	Real m_bounceSecondPercentIndent;
	KindOfMaskType m_garrisonHitKillRequiredKindOf;
	KindOfMaskType m_garrisonHitKillForbiddenKindOf;
	UnsignedInt m_garrisonHitKillCount;
	const FXList* m_garrisonHitKillFX;
	const FXList* m_groundHitFX;
	const FXList* m_groundBounceFX;
	const WeaponTemplate* m_groundHitWeapon;
	const WeaponTemplate* m_groundBounceWeapon;
	Real m_flightPathAdjustDistPerFrame;
	Bool m_ignoreTerrainHeight;
	Real m_curveFlattenMinDist;
	UnsignedInt m_invisibleFrames;
	UnsignedInt m_fadeInTime;	///< in frames
	EmotionType m_preLandingEmotion;	///< of the objects near the target

	BezierProjectileBehaviorModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: it does not fly. In the original it is a projectile and a collide module, too */
//-------------------------------------------------------------------------------------------------
class BezierProjectileBehavior : public UpdateModule
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( BezierProjectileBehavior, "BezierProjectileBehavior" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( BezierProjectileBehavior, BezierProjectileBehaviorModuleData )

public:

	BezierProjectileBehavior( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration

	virtual UpdateSleepTime update();
};

#endif // _BEZIERPROJECTILEBEHAVIOR_H_
