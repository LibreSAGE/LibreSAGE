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

// FILE: EmotionNugget.cpp ////////////////////////////////////////////////////////////////////////
// Desc:   One emotion of a unit, such as fear or cheering
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine
#include "EmotionNugget.h"

// The names of the arrays are guessed.
static const char *TheEmotionTypeNames[] =
{
	"TAUNT",
	"CHEER",
	"HERO_CHEER",
	"POINT",
	"FEAR",
	"UNCONTROLLABLE_FEAR",
	"TERROR",
	"DOOM",
	"QUARRELSOME",
	"ALERT",

	NULL
};

static const char *TheEmotionAIStateNames[] =
{
	"BACK_AWAY",
	"AVOID_SCARER",
	"IDLE",
	"RUN_AWAY_PANIC",
	"FACE_OBJECT",
	"QUARREL",

	NULL
};

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
EmotionNugget::EmotionNugget() :
	m_type( EMOTION_NONE ),
	m_ignoreIfUnitIdle( FALSE ),
	m_ignoreIfUnitBusy( FALSE ),
	m_duration( 0 ),
	m_inactiveDuration( 0 ),
	m_inactiveDurationSameObject( 0 ),
	m_inactiveDurationSameType( 0 ),
	m_ignoreIfAI( FALSE ),
	m_ignoreIfHuman( FALSE ),
	m_startFXList( NULL ),
	m_updateFXList( NULL ),
	m_endFXList( NULL ),
	m_attributeStartDelay( 0 ),
	m_attributeModifierWhileEmotionActive( FALSE ),
	m_attributeDuration( 0xFFFFFFFF ),
	m_aiState( EMOTIONAI_NONE ),
	m_aiLockDuration( 0 )
{
	m_enemyThreatLimit.m_compare = 0;
	m_enemyThreatLimit.m_threat = 0;
	m_friendThreatLimit.m_compare = 0;
	m_friendThreatLimit.m_threat = 0;
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
/*static*/ void EmotionNugget::parseEmotionType( INI *ini, void *instance, void *store, const void * /*userData*/ )
{
	INI::parseIndexList( ini, instance, store, TheEmotionTypeNames );
}

//-------------------------------------------------------------------------------------------------
/** The name of this function is guessed. */
//-------------------------------------------------------------------------------------------------
static void parseThreatAbove( INI *ini, void *instance, void *store, const void * /*userData*/ )
{
	EmotionNugget::ThreatLimit *limit = (EmotionNugget::ThreatLimit *)store;
	limit->m_compare = -1;
	INI::parseUnsignedInt( ini, instance, &limit->m_threat, NULL );
}

//-------------------------------------------------------------------------------------------------
/** The name of this function is guessed. */
//-------------------------------------------------------------------------------------------------
static void parseThreatBelow( INI *ini, void *instance, void *store, const void * /*userData*/ )
{
	EmotionNugget::ThreatLimit *limit = (EmotionNugget::ThreatLimit *)store;
	limit->m_compare = 1;
	INI::parseUnsignedInt( ini, instance, &limit->m_threat, NULL );
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
/*static*/ const FieldParse *EmotionNugget::getFieldParse()
{
	static const FieldParse fieldParse[] =
	{
		{ "Type", EmotionNugget::parseEmotionType, NULL, offsetof( EmotionNugget, m_type ) },
		{ "IgnoreIfUnitIdle", INI::parseBool, NULL, offsetof( EmotionNugget, m_ignoreIfUnitIdle ) },
		{ "IgnoreIfUnitBusy", INI::parseBool, NULL, offsetof( EmotionNugget, m_ignoreIfUnitBusy ) },
		{ "Duration", INI::parseDurationUnsignedInt, NULL, offsetof( EmotionNugget, m_duration ) },
		{ "InactiveDuration", INI::parseDurationUnsignedInt, NULL, offsetof( EmotionNugget, m_inactiveDuration ) },
		{ "InactiveDurationSameObject", INI::parseDurationUnsignedInt, NULL, offsetof( EmotionNugget, m_inactiveDurationSameObject ) },
		{ "InactiveDurationSameType", INI::parseDurationUnsignedInt, NULL, offsetof( EmotionNugget, m_inactiveDurationSameType ) },
		{ "OnlyIfEnemyThreatAbove", parseThreatAbove, NULL, offsetof( EmotionNugget, m_enemyThreatLimit ) },
		{ "OnlyIfEnemyThreatBelow", parseThreatBelow, NULL, offsetof( EmotionNugget, m_enemyThreatLimit ) },
		{ "OnlyIfFriendThreatAbove", parseThreatAbove, NULL, offsetof( EmotionNugget, m_friendThreatLimit ) },
		{ "OnlyIfFriendThreatBelow", parseThreatBelow, NULL, offsetof( EmotionNugget, m_friendThreatLimit ) },
		{ "IgnoreIfAI", INI::parseBool, NULL, offsetof( EmotionNugget, m_ignoreIfAI ) },
		{ "IgnoreIfHuman", INI::parseBool, NULL, offsetof( EmotionNugget, m_ignoreIfHuman ) },
		{ "StartFXList", INI::parseFXList, NULL, offsetof( EmotionNugget, m_startFXList ) },
		{ "UpdateFXList", INI::parseFXList, NULL, offsetof( EmotionNugget, m_updateFXList ) },
		{ "EndFXList", INI::parseFXList, NULL, offsetof( EmotionNugget, m_endFXList ) },
		{ "AttributeModifier", INI::parseAsciiString, NULL, offsetof( EmotionNugget, m_attributeModifier ) },
		{ "AttributeStartDelay", INI::parseDurationUnsignedInt, NULL, offsetof( EmotionNugget, m_attributeStartDelay ) },
		{ "AttributeModifierWhileEmotionActive", INI::parseBool, NULL, offsetof( EmotionNugget, m_attributeModifierWhileEmotionActive ) },
		{ "AttributeDuration", INI::parseDurationUnsignedInt, NULL, offsetof( EmotionNugget, m_attributeDuration ) },
		{ "AIState", INI::parseIndexList, TheEmotionAIStateNames, offsetof( EmotionNugget, m_aiState ) },
		{ "AILockDuration", INI::parseDurationUnsignedInt, NULL, offsetof( EmotionNugget, m_aiLockDuration ) },
		{ "ModelConditions", ModelConditionFlags::parseFromINI, NULL, offsetof( EmotionNugget, m_modelConditions ) },
		{ "ModelConditionsClear", ModelConditionFlags::parseFromINI, NULL, offsetof( EmotionNugget, m_modelConditionsClear ) },
		{ "ModelConditionsSetOnExit", ModelConditionFlags::parseFromINI, NULL, offsetof( EmotionNugget, m_modelConditionsSetOnExit ) },
		{ "ModelConditionsClearOnExit", ModelConditionFlags::parseFromINI, NULL, offsetof( EmotionNugget, m_modelConditionsClearOnExit ) },
		{ "LuaEvent", INI::parseAsciiString, NULL, offsetof( EmotionNugget, m_luaEvent ) },
		{ 0, 0, 0, 0 }
	};
	return fieldParse;
}
