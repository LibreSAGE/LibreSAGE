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

// FILE: EmotionNugget.h //////////////////////////////////////////////////////////////////////////
// Desc:   One emotion of a unit, such as fear or cheering
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#ifndef _EMOTIONNUGGET_H_
#define _EMOTIONNUGGET_H_

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "Common/INI.h"
#include "Common/ModelState.h"

class FXList;

// The names of the types and members are guessed.

//-------------------------------------------------------------------------------------------------
enum EmotionType
{
	EMOTION_NONE = -1,

	EMOTION_TAUNT = 0,
	EMOTION_CHEER,
	EMOTION_HERO_CHEER,
	EMOTION_POINT,
	EMOTION_FEAR,
	EMOTION_UNCONTROLLABLE_FEAR,
	EMOTION_TERROR,
	EMOTION_DOOM,
	EMOTION_QUARRELSOME,
	EMOTION_ALERT
};

//-------------------------------------------------------------------------------------------------
enum EmotionAIState
{
	EMOTIONAI_NONE = -1,

	EMOTIONAI_BACK_AWAY = 0,
	EMOTIONAI_AVOID_SCARER,
	EMOTIONAI_IDLE,
	EMOTIONAI_RUN_AWAY_PANIC,
	EMOTIONAI_FACE_OBJECT,
	EMOTIONAI_QUARREL
};

//-------------------------------------------------------------------------------------------------
/** @todo only read, and only as the OVERRIDE of EmotionTrackerUpdate. The EmotionNugget blocks need
		the same fields, and CopyFrom, which starts with the fields of another one. */
//-------------------------------------------------------------------------------------------------
class EmotionNugget
{
public:

	struct ThreatLimit
	{
		Int m_compare;								///< 1 for below, -1 for above, 0 for none
		UnsignedInt m_threat;
	};

	AsciiString m_name;
	EmotionType m_type;
	Bool m_ignoreIfUnitIdle;
	Bool m_ignoreIfUnitBusy;
	UnsignedInt m_duration;
	UnsignedInt m_inactiveDuration;
	UnsignedInt m_inactiveDurationSameObject;
	UnsignedInt m_inactiveDurationSameType;
	ThreatLimit m_enemyThreatLimit;
	ThreatLimit m_friendThreatLimit;
	Bool m_ignoreIfAI;
	Bool m_ignoreIfHuman;
	const FXList* m_startFXList;
	const FXList* m_updateFXList;
	const FXList* m_endFXList;
	AsciiString m_attributeModifier;			///< name of a ModifierList
	UnsignedInt m_attributeStartDelay;
	Bool m_attributeModifierWhileEmotionActive;
	UnsignedInt m_attributeDuration;			///< 0xFFFFFFFF for none
	EmotionAIState m_aiState;
	UnsignedInt m_aiLockDuration;
	ModelConditionFlags m_modelConditions;		///< set while the emotion lasts
	ModelConditionFlags m_modelConditionsClear;	///< cleared while the emotion lasts
	ModelConditionFlags m_modelConditionsSetOnExit;
	ModelConditionFlags m_modelConditionsClearOnExit;
	AsciiString m_luaEvent;

	EmotionNugget();

	static const FieldParse *getFieldParse();
	static void parseEmotionType( INI *ini, void *instance, void *store, const void *userData );
};

#endif // _EMOTIONNUGGET_H_
