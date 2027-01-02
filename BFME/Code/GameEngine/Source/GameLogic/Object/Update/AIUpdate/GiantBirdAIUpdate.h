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

// FILE: GiantBirdAIUpdate.h //////////////////////////////////////////////////////////////////////
// Desc:   The AI of an eagle or a fell beast, which can grab and drop units
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _GIANTBIRDAIUPDATE_H_
#define _GIANTBIRDAIUPDATE_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "GameLogic/Module/AIUpdate.h"

// The names of the members are guessed.

class FXList;

//-------------------------------------------------------------------------------------------------
class GiantBirdAIUpdateModuleData : public AIUpdateModuleData
{
public:
	Real m_grabTossTimeTrigger;
	Real m_grabTossHeightTrigger;
	Real m_followThroughDistance;	///< how far it flies on after an attack
	Real m_followThroughCheckStep;
	Real m_followThroughGradient;
	const FXList* m_tossFX;
	LocomotorSetType m_attackLocomotorType;
	LocomotorSetType m_returnForAmmoLocomotorType;

	GiantBirdAIUpdateModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: it behaves like an AIUpdateInterface */
//-------------------------------------------------------------------------------------------------
class GiantBirdAIUpdate : public AIUpdateInterface
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( GiantBirdAIUpdate, "GiantBirdAIUpdate" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( GiantBirdAIUpdate, GiantBirdAIUpdateModuleData )

public:

	GiantBirdAIUpdate( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration
};

#endif // _GIANTBIRDAIUPDATE_H_
