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

// FILE: FadeAndDieOrnamentUpdate.h ///////////////////////////////////////////////////////////////
// Desc:   An ornament that follows an object, fades in and out and disappears
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _FADEANDDIEORNAMENTUPDATE_H_
#define _FADEANDDIEORNAMENTUPDATE_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "GameLogic/Module/UpdateModule.h"

// The names of the members and types are guessed.

//-------------------------------------------------------------------------------------------------
struct FadeEnvelope
{
	Real m_initialOpacity;
	Real m_peakOpacity;
	Real m_sustainOpacity;
	UnsignedInt m_initialDelay;
	UnsignedInt m_attackTime;
	UnsignedInt m_decayTime;
	UnsignedInt m_sustainTime;
	UnsignedInt m_releaseTime;

	FadeEnvelope();
};

//-------------------------------------------------------------------------------------------------
class FadeAndDieOrnamentUpdateModuleData : public UpdateModuleData
{
public:
	AsciiString m_attachToTargetBone;
	FadeEnvelope m_envelope;
	Bool m_followTarget;	///< the original reads it like Envelope, so it ignores the No of its own data

	FadeAndDieOrnamentUpdateModuleData();

	static void buildFieldParse( MultiIniFieldParse& p );
};

//-------------------------------------------------------------------------------------------------
/** @todo only read: it stays visible */
//-------------------------------------------------------------------------------------------------
class FadeAndDieOrnamentUpdate : public UpdateModule
{

	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE( FadeAndDieOrnamentUpdate, "FadeAndDieOrnamentUpdate" )
	MAKE_STANDARD_MODULE_MACRO_WITH_MODULE_DATA( FadeAndDieOrnamentUpdate, FadeAndDieOrnamentUpdateModuleData )

public:

	FadeAndDieOrnamentUpdate( Thing *thing, const ModuleData* moduleData );
	// virtual destructor prototype provided by memory pool declaration

	virtual UpdateSleepTime update();
};

#endif // _FADEANDDIEORNAMENTUPDATE_H_
