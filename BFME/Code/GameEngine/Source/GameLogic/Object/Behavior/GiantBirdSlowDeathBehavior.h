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

// FILE: GiantBirdSlowDeathBehavior.h /////////////////////////////////////////////////////////////
// Desc:   Lets a giant bird, such as an eagle, fall down
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _GIANTBIRDSLOWDEATHBEHAVIOR_H_
#define _GIANTBIRDSLOWDEATHBEHAVIOR_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "Common/AudioEventRTS.h"
#include "GameLogic/Module/SlowDeathBehavior.h"

// The names of the members are guessed.

class FXList;
class ObjectCreationList;

//-------------------------------------------------------------------------------------------------
class GiantBirdSlowDeathBehaviorModuleData : public SlowDeathBehaviorModuleData
{
public:
	const FXList* m_fxHitGround;
	const ObjectCreationList* m_oclHitGround;
	Real m_delayFromGroundToFinalDeath;
	AudioEventRTS m_soundDeathLoop;
	KindOfMaskType m_crashAvoidKindOfs;
	Real m_crashAvoidRadius;
	Real m_crashAvoidStrength;
	Bool m_needToMaintainFlailingHeight;

	GiantBirdSlowDeathBehaviorModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: it dies like a SlowDeathBehavior. The data of the original does not use it */
//-------------------------------------------------------------------------------------------------
class GiantBirdSlowDeathBehavior : public SlowDeathBehavior
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( GiantBirdSlowDeathBehavior, "GiantBirdSlowDeathBehavior" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( GiantBirdSlowDeathBehavior, GiantBirdSlowDeathBehaviorModuleData )

public:

	GiantBirdSlowDeathBehavior( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration
};

#endif // _GIANTBIRDSLOWDEATHBEHAVIOR_H_
