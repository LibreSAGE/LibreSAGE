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

// FILE: Weapon.cpp ///////////////////////////////////////////////////////////////////////////////
// Desc:   The fields of weapons that Generals and Zero Hour do not have. The rest is still in the
//         Weapon.cpp of Zero Hour
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine

#define DEFINE_DAMAGEFXTYPE_NAMES

#include "GameLogic/Weapon.h"

#include <ini/INI.h>

//-------------------------------------------------------------------------------------------------
static const char *const FXTriggerNames[] = { "NONE", "CATAPULT_ROCK", "TREBUCHET_ROCK", NULL };

//-------------------------------------------------------------------------------------------------
static void parseAllVetLevelsFXList( INI* ini, void* /*instance*/, void * store, const void* /*userData*/ )
{
	const FXList* fx = NULL;
	INI::parseFXList(ini, NULL, &fx, NULL);
	for (Int i = LEVEL_FIRST; i <= LEVEL_LAST; ++i)
		((const FXList**)store)[i] = fx;
}

//-------------------------------------------------------------------------------------------------
/*static*/ const FieldParse *WeaponEffectNugget::getFieldParse()
{
	static const FieldParse myFieldParse[] =
	{
		{ "RequiredUpgradeNames",					INI::parseAsciiStringVector,				NULL, offsetof( WeaponEffectNugget, m_requiredUpgradeNames ) },
		{ "ForbiddenUpgradeNames",				INI::parseAsciiStringVector,				NULL, offsetof( WeaponEffectNugget, m_forbiddenUpgradeNames ) },
		{ "SpecialObjectFilter",					INI::parseAsciiStringVector,				NULL, offsetof( WeaponEffectNugget, m_specialObjectFilter ) },
		{ NULL, NULL, NULL, 0 }
	};
	return myFieldParse;
}

//-------------------------------------------------------------------------------------------------
/*static*/ void WeaponEffectNugget::parseNugget(INI *ini, void *weaponTemplate, WeaponEffectNugget *nugget, const FieldParse *fieldParse)
{
	((WeaponTemplate*)weaponTemplate)->addNugget(nugget);

	MultiIniFieldParse p;
	p.add(fieldParse);
	p.add(WeaponEffectNugget::getFieldParse());
	ini->initFromINIMulti(nugget, p);
}

//-------------------------------------------------------------------------------------------------
// The original has files of their own for some nuggets, see WeaponEffects. Those of the nuggets here are
// not known.
//-------------------------------------------------------------------------------------------------
class AttributeModifierNugget : public WeaponEffectNugget
{
	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE(AttributeModifierNugget, "AttributeModifierNugget")
public:

	AttributeModifierNugget() :
		m_damageFXType(DAMAGEFXTYPE_UNDEFINED),
		m_radius(0.0f),
		m_damageArc(PI)
	{
	}

	static void parse(INI *ini, void *instance, void * /*store*/, const void * /*userData*/)
	{
		static const FieldParse myFieldParse[] =
		{
			{ "AttributeModifier",						INI::parseAsciiString,							NULL, offsetof( AttributeModifierNugget, m_attributeModifier ) },
			{ "DamageFXType",									INI::parseIndexList,								TheDamageFXTypeNames, offsetof( AttributeModifierNugget, m_damageFXType ) },
			{ "Radius",												INI::parseReal,											NULL, offsetof( AttributeModifierNugget, m_radius ) },
			{ "DamageArc",										INI::parseAngleReal,								NULL, offsetof( AttributeModifierNugget, m_damageArc ) },
			{ NULL, NULL, NULL, 0 }
		};

		parseNugget(ini, instance, newInstance(AttributeModifierNugget), myFieldParse);
	}

private:

	/// @todo only read so far
	AsciiString		m_attributeModifier;
	DamageFXType	m_damageFXType;
	Real					m_radius;
	Real					m_damageArc;		///< to each side
};
EMPTY_DTOR(AttributeModifierNugget)

//-------------------------------------------------------------------------------------------------
class DamageFieldNugget : public WeaponEffectNugget
{
	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE(DamageFieldNugget, "DamageFieldNugget")
public:

	DamageFieldNugget() :
		m_duration(0)
	{
	}

	static void parse(INI *ini, void *instance, void * /*store*/, const void * /*userData*/)
	{
		static const FieldParse myFieldParse[] =
		{
			{ "WeaponTemplateName",						INI::parseAsciiString,							NULL, offsetof( DamageFieldNugget, m_weaponTemplateName ) },
			{ "Duration",											INI::parseDurationUnsignedInt,			NULL, offsetof( DamageFieldNugget, m_duration ) },
			{ NULL, NULL, NULL, 0 }
		};

		parseNugget(ini, instance, newInstance(DamageFieldNugget), myFieldParse);
	}

private:

	/// @todo only read so far
	AsciiString		m_weaponTemplateName;
	UnsignedInt		m_duration;
};
EMPTY_DTOR(DamageFieldNugget)

//-------------------------------------------------------------------------------------------------
class GrabNugget : public WeaponEffectNugget
{
	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE(GrabNugget, "GrabNugget")
public:

	GrabNugget() :
		m_containTargetOnEffect(TRUE),
		m_impactTargetOnEffect(FALSE),
		m_shockWaveAmount(0.0f),
		m_shockWaveRadius(0.0f),
		m_shockWaveTaperOff(0.0f),
		m_shockWaveSpeed(0.0f),
		m_shockWaveZMult(1.0f)
	{
	}

	static void parse(INI *ini, void *instance, void * /*store*/, const void * /*userData*/)
	{
		static const FieldParse myFieldParse[] =
		{
			{ "ContainTargetOnEffect",				INI::parseBool,											NULL, offsetof( GrabNugget, m_containTargetOnEffect ) },
			{ "ImpactTargetOnEffect",					INI::parseBool,											NULL, offsetof( GrabNugget, m_impactTargetOnEffect ) },
			{ "ShockWaveAmount",							INI::parseReal,											NULL, offsetof( GrabNugget, m_shockWaveAmount ) },
			{ "ShockWaveRadius",							INI::parseReal,											NULL, offsetof( GrabNugget, m_shockWaveRadius ) },
			{ "ShockWaveTaperOff",						INI::parseReal,											NULL, offsetof( GrabNugget, m_shockWaveTaperOff ) },
			{ "ShockWaveSpeed",								INI::parseReal,											NULL, offsetof( GrabNugget, m_shockWaveSpeed ) },
			{ "ShockWaveZMult",								INI::parseReal,											NULL, offsetof( GrabNugget, m_shockWaveZMult ) },
			{ NULL, NULL, NULL, 0 }
		};

		parseNugget(ini, instance, newInstance(GrabNugget), myFieldParse);
	}

private:

	/// @todo only read so far
	Bool					m_containTargetOnEffect;
	Bool					m_impactTargetOnEffect;
	Real					m_shockWaveAmount;
	Real					m_shockWaveRadius;
	Real					m_shockWaveTaperOff;
	Real					m_shockWaveSpeed;
	Real					m_shockWaveZMult;
};
EMPTY_DTOR(GrabNugget)

//-------------------------------------------------------------------------------------------------
class HordeAttackNugget : public WeaponEffectNugget
{
	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE(HordeAttackNugget, "HordeAttackNugget")
public:

	HordeAttackNugget()
	{
	}

	static void parse(INI *ini, void *instance, void * /*store*/, const void * /*userData*/)
	{
		static const FieldParse myFieldParse[] =
		{
			{ NULL, NULL, NULL, 0 }
		};

		parseNugget(ini, instance, newInstance(HordeAttackNugget), myFieldParse);
	}

};
EMPTY_DTOR(HordeAttackNugget)

//-------------------------------------------------------------------------------------------------
class LuaEventNugget : public WeaponEffectNugget
{
	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE(LuaEventNugget, "LuaEventNugget")
public:

	LuaEventNugget() :
		m_radius(0.0f),
		m_sendToEnemies(FALSE),
		m_sendToAllies(FALSE),
		m_sendToNeutral(FALSE)
	{
	}

	static void parse(INI *ini, void *instance, void * /*store*/, const void * /*userData*/)
	{
		static const FieldParse myFieldParse[] =
		{
			{ "LuaEvent",											INI::parseAsciiString,							NULL, offsetof( LuaEventNugget, m_luaEvent ) },
			{ "Radius",												INI::parseReal,											NULL, offsetof( LuaEventNugget, m_radius ) },
			{ "SendToEnemies",								INI::parseBool,											NULL, offsetof( LuaEventNugget, m_sendToEnemies ) },
			{ "SendToAllies",									INI::parseBool,											NULL, offsetof( LuaEventNugget, m_sendToAllies ) },
			{ "SendToNeutral",								INI::parseBool,											NULL, offsetof( LuaEventNugget, m_sendToNeutral ) },
			{ NULL, NULL, NULL, 0 }
		};

		parseNugget(ini, instance, newInstance(LuaEventNugget), myFieldParse);
	}

private:

	/// @todo only read so far
	AsciiString		m_luaEvent;
	Real					m_radius;
	Bool					m_sendToEnemies;
	Bool					m_sendToAllies;
	Bool					m_sendToNeutral;
};
EMPTY_DTOR(LuaEventNugget)

//-------------------------------------------------------------------------------------------------
class ParalyzeNugget : public WeaponEffectNugget
{
	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE(ParalyzeNugget, "ParalyzeNugget")
public:

	ParalyzeNugget() :
		m_radius(0.0f),
		m_duration(0),
		m_damageArc(PI),
		m_paralyzeFX(NULL)
	{
	}

	static void parse(INI *ini, void *instance, void * /*store*/, const void * /*userData*/)
	{
		static const FieldParse myFieldParse[] =
		{
			{ "Radius",												INI::parseReal,											NULL, offsetof( ParalyzeNugget, m_radius ) },
			{ "Duration",											INI::parseDurationUnsignedInt,			NULL, offsetof( ParalyzeNugget, m_duration ) },
			{ "DamageArc",										INI::parseAngleReal,								NULL, offsetof( ParalyzeNugget, m_damageArc ) },
			{ "ParalyzeFX",										INI::parseFXList,										NULL, offsetof( ParalyzeNugget, m_paralyzeFX ) },
			{ NULL, NULL, NULL, 0 }
		};

		parseNugget(ini, instance, newInstance(ParalyzeNugget), myFieldParse);
	}

private:

	/// @todo only read so far
	Real					m_radius;
	UnsignedInt		m_duration;
	Real					m_damageArc;		///< to each side
	const FXList*	m_paralyzeFX;
};
EMPTY_DTOR(ParalyzeNugget)

//-------------------------------------------------------------------------------------------------
class SpawnAndFadeNugget : public WeaponEffectNugget
{
	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE(SpawnAndFadeNugget, "SpawnAndFadeNugget")
public:

	SpawnAndFadeNugget()
	{
		m_spawnOffset.x = m_spawnOffset.y = m_spawnOffset.z = 0.0f;
	}

	static void parse(INI *ini, void *instance, void * /*store*/, const void * /*userData*/)
	{
		static const FieldParse myFieldParse[] =
		{
			{ "ObjectTargetFilter",						INI::parseAsciiStringVector,				NULL, offsetof( SpawnAndFadeNugget, m_objectTargetFilter ) },
			{ "SpawnedObjectName",						INI::parseAsciiString,							NULL, offsetof( SpawnAndFadeNugget, m_spawnedObjectName ) },
			{ "SpawnOffset",									INI::parseCoord3D,									NULL, offsetof( SpawnAndFadeNugget, m_spawnOffset ) },
			{ NULL, NULL, NULL, 0 }
		};

		parseNugget(ini, instance, newInstance(SpawnAndFadeNugget), myFieldParse);
	}

private:

	/// @todo only read so far
	std::vector<AsciiString>	m_objectTargetFilter;		///< see ObjectFilter.cpp
	AsciiString		m_spawnedObjectName;
	Coord3D				m_spawnOffset;
};
EMPTY_DTOR(SpawnAndFadeNugget)

//-------------------------------------------------------------------------------------------------
class SpecialModelConditionNugget : public WeaponEffectNugget
{
	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE(SpecialModelConditionNugget, "SpecialModelConditionNugget")
public:

	SpecialModelConditionNugget() :
		m_modelConditionDuration(0)
	{
	}

	static void parse(INI *ini, void *instance, void * /*store*/, const void * /*userData*/)
	{
		static const FieldParse myFieldParse[] =
		{
			{ "ModelConditionNames",					INI::parseAsciiStringVector,				NULL, offsetof( SpecialModelConditionNugget, m_modelConditionNames ) },
			{ "ModelConditionDuration",				INI::parseDurationUnsignedInt,			NULL, offsetof( SpecialModelConditionNugget, m_modelConditionDuration ) },
			{ NULL, NULL, NULL, 0 }
		};

		parseNugget(ini, instance, newInstance(SpecialModelConditionNugget), myFieldParse);
	}

private:

	/// @todo only read so far
	std::vector<AsciiString>	m_modelConditionNames;
	UnsignedInt		m_modelConditionDuration;
};
EMPTY_DTOR(SpecialModelConditionNugget)

//-------------------------------------------------------------------------------------------------
class WeaponOCLNugget : public WeaponEffectNugget
{
	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE(WeaponOCLNugget, "WeaponOCLNugget")
public:

	WeaponOCLNugget()
	{
	}

	static void parse(INI *ini, void *instance, void * /*store*/, const void * /*userData*/)
	{
		static const FieldParse myFieldParse[] =
		{
			{ "WeaponOCLName",								INI::parseAsciiString,							NULL, offsetof( WeaponOCLNugget, m_weaponOCLName ) },
			{ NULL, NULL, NULL, 0 }
		};

		parseNugget(ini, instance, newInstance(WeaponOCLNugget), myFieldParse);
	}

private:

	/// @todo only read so far
	AsciiString		m_weaponOCLName;
};
EMPTY_DTOR(WeaponOCLNugget)

//-------------------------------------------------------------------------------------------------
/*static*/ const FieldParse WeaponTemplate::TheBFMEFieldParseTable[] =
{
	{ "AimDirection",									INI::parseAngleReal,								NULL, offsetof( WeaponTemplate, m_aimDirection ) },
	{ "ScatterIndependently",					INI::parseBool,											NULL, offsetof( WeaponTemplate, m_scatterIndependently ) },
	{ "DisableScatterForTargetsOnWall",	INI::parseBool,											NULL, offsetof( WeaponTemplate, m_disableScatterForTargetsOnWall ) },
	{ "MaxWeaponSpeed",								INI::parseVelocityReal,							NULL, offsetof( WeaponTemplate, m_maxWeaponSpeed ) },
	{ "CanBeDodged",									INI::parseBool,											NULL, offsetof( WeaponTemplate, m_canBeDodged ) },
	{ "IdleAfterFiringDelay",					INI::parseDurationUnsignedInt,			NULL, offsetof( WeaponTemplate, m_idleAfterFiringDelay ) },
	{ "HoldAfterFiringDelay",					INI::parseDurationUnsignedInt,			NULL, offsetof( WeaponTemplate, m_holdAfterFiringDelay ) },
	{ "CanFireWhileMoving",						INI::parseBool,											NULL, offsetof( WeaponTemplate, m_canFireWhileMoving ) },
	{ "CanFireWhileCharging",					INI::parseBool,											NULL, offsetof( WeaponTemplate, m_canFireWhileCharging ) },
	{ "CanSwoop",											INI::parseBool,											NULL, offsetof( WeaponTemplate, m_canSwoop ) },
	{ "PreferredTargetBone",					INI::parseAsciiString,							NULL, offsetof( WeaponTemplate, m_preferredTargetBone ) },
	{ "ProjectileFilterInContainer",	INI::parseAsciiStringVector,				NULL, offsetof( WeaponTemplate, m_projectileFilterInContainer ) },
	{ "ProjectileSelf",								INI::parseBool,											NULL, offsetof( WeaponTemplate, m_projectileSelf ) },
	{ "MeleeWeapon",									INI::parseBool,											NULL, offsetof( WeaponTemplate, m_meleeWeapon ) },
	{ "ChaseWeapon",									INI::parseBool,											NULL, offsetof( WeaponTemplate, m_chaseWeapon ) },
	{ "HitStoredTarget",							INI::parseBool,											NULL, offsetof( WeaponTemplate, m_hitStoredTarget ) },
	{ "FiringDuration",								INI::parseDurationUnsignedInt,			NULL, offsetof( WeaponTemplate, m_firingDuration ) },
	{ "IgnoreLinearFirstTarget",			INI::parseBool,											NULL, offsetof( WeaponTemplate, m_ignoreLinearFirstTarget ) },
	{ "ForceDisplayPercentReady",			INI::parseBool,											NULL, offsetof( WeaponTemplate, m_forceDisplayPercentReady ) },
	{ "IsAimingWeapon",								INI::parseBool,											NULL, offsetof( WeaponTemplate, m_isAimingWeapon ) },
	{ "NoVictimNeeded",								INI::parseBool,											NULL, offsetof( WeaponTemplate, m_noVictimNeeded ) },
	{ "RotatingTurret",								INI::parseBool,											NULL, offsetof( WeaponTemplate, m_rotatingTurret ) },
	{ "HitPercentage",								INI::parsePercentToReal,						NULL, offsetof( WeaponTemplate, m_hitPercentage ) },
	{ "HitPassengerPercentage",				INI::parsePercentToReal,						NULL, offsetof( WeaponTemplate, m_hitPassengerPercentage ) },
	{ "PreAttackRandomAmount",				INI::parseDurationUnsignedInt,			NULL, offsetof( WeaponTemplate, m_preAttackRandomAmount ) },
	{ "PassengerProportionalAttack",	INI::parseBool,											NULL, offsetof( WeaponTemplate, m_passengerProportionalAttack ) },
	{ "MaxAttackPassengers",					INI::parseInt,											NULL, offsetof( WeaponTemplate, m_maxAttackPassengers ) },
	{ "FinishAttackOnceStarted",			INI::parseBool,											NULL, offsetof( WeaponTemplate, m_finishAttackOnceStarted ) },
	{ "OverrideVoiceAttackSound",			INI::parseAudioEventRTS,						NULL, offsetof( WeaponTemplate, m_overrideVoiceAttackSound ) },
	{ "OverrideVoiceAttackGroupSound",	INI::parseAudioEventRTS,						NULL, offsetof( WeaponTemplate, m_overrideVoiceAttackGroupSound ) },
	{ "OverrideVoiceAttack2Sound",		INI::parseAudioEventRTS,						NULL, offsetof( WeaponTemplate, m_overrideVoiceAttack2Sound ) },
	{ "OverrideVoiceAttackGroup2Sound",	INI::parseAudioEventRTS,						NULL, offsetof( WeaponTemplate, m_overrideVoiceAttackGroup2Sound ) },
	{ "OverrideVoiceEnterStateAttackSound",	INI::parseAudioEventRTS,						NULL, offsetof( WeaponTemplate, m_overrideVoiceEnterStateAttackSound ) },
	{ "OverrideVoiceEnterStateAttackGroupSound",	INI::parseAudioEventRTS,						NULL, offsetof( WeaponTemplate, m_overrideVoiceEnterStateAttackGroupSound ) },
	{ "OverrideVoiceEnterStateAttack2Sound",	INI::parseAudioEventRTS,						NULL, offsetof( WeaponTemplate, m_overrideVoiceEnterStateAttack2Sound ) },
	{ "OverrideVoiceEnterStateAttackGroup2Sound",	INI::parseAudioEventRTS,						NULL, offsetof( WeaponTemplate, m_overrideVoiceEnterStateAttackGroup2Sound ) },
	{ "RestrictedHeightRange",				INI::parseReal,											NULL, offsetof( WeaponTemplate, m_restrictedHeightRange ) },
	{ "CannotTargetCastleVictims",		INI::parseBool,											NULL, offsetof( WeaponTemplate, m_cannotTargetCastleVictims ) },
	{ "RequireFollowThru",						INI::parseBool,											NULL, offsetof( WeaponTemplate, m_requireFollowThru ) },
	{ "ShareTimers",									INI::parseBool,											NULL, offsetof( WeaponTemplate, m_shareTimers ) },
	{ "ShouldPlayUnderAttackEvaEvent",	INI::parseBool,											NULL, offsetof( WeaponTemplate, m_shouldPlayUnderAttackEvaEvent ) },
	{ "FXTrigger",										INI::parseIndexList,								FXTriggerNames, offsetof( WeaponTemplate, m_fxTrigger ) },
	{ "DamageFXType",									INI::parseIndexList,								TheDamageFXTypeNames, offsetof( WeaponTemplate, m_damageFXType ) },
	{ "PreAttackFX",									parseAllVetLevelsFXList,						NULL, offsetof( WeaponTemplate, m_preAttackFXs ) },
	{ "AntiStructure",								INI::parseBitInInt32,								(void*)WEAPON_ANTI_STRUCTURE, offsetof( WeaponTemplate, m_antiMask ) },
	{ "AntiAirborneMonster",					INI::parseBitInInt32,								(void*)WEAPON_ANTI_AIRBORNE_MONSTER, offsetof( WeaponTemplate, m_antiMask ) },
	{ "ClipReloadTime",								WeaponTemplate::parseClipReloadTime,	NULL, 0 },
	{ "LinearTarget",									WeaponTemplate::parseLinearTarget,	NULL, 0 },
	{ "ClearNuggets",									WeaponTemplate::parseClearNuggets,	NULL, 0 },
	{ "DamageNugget",									WeaponTemplate::parseDamageNugget,	NULL, 0 },
	{ "MetaImpactNugget",							WeaponTemplate::parseMetaImpactNugget,	NULL, 0 },
	{ "ProjectileNugget",							WeaponTemplate::parseProjectileNugget,	NULL, 0 },
	{ "AttributeModifierNugget",			AttributeModifierNugget::parse,			NULL, 0 },
	{ "DamageFieldNugget",						DamageFieldNugget::parse,						NULL, 0 },
	{ "GrabNugget",										GrabNugget::parse,									NULL, 0 },
	{ "HordeAttackNugget",						HordeAttackNugget::parse,						NULL, 0 },
	{ "LuaEventNugget",								LuaEventNugget::parse,							NULL, 0 },
	{ "ParalyzeNugget",								ParalyzeNugget::parse,							NULL, 0 },
	{ "SpawnAndFadeNugget",						SpawnAndFadeNugget::parse,					NULL, 0 },
	{ "SpecialModelConditionNugget",	SpecialModelConditionNugget::parse,	NULL, 0 },
	{ "WeaponOCLNugget",							WeaponOCLNugget::parse,							NULL, 0 },
	{ NULL, NULL, NULL, 0 }
};

//-------------------------------------------------------------------------------------------------
/// One time, or "Min:1000 Max:2000"
/*static*/ void WeaponTemplate::parseClipReloadTime( INI* ini, void *instance, void * /*store*/, const void* /*userData*/ )
{
	WeaponTemplate* self = (WeaponTemplate*)instance;

	const char* token = ini->getNextToken(ini->getSepsColon());
	Int minTime, maxTime;
	if (stricmp(token, "Min") == 0)
	{
		minTime = maxTime = INI::scanInt(ini->getNextToken(ini->getSepsColon()));
		token = ini->getNextTokenOrNull(ini->getSepsColon());
		if (token && stricmp(token, "Max") == 0)
			maxTime = INI::scanInt(ini->getNextToken(ini->getSepsColon()));
	}
	else
		minTime = maxTime = INI::scanInt(token);

	self->m_clipReloadTime = ceilf(ConvertDurationFromMsecsToFrames((Real)minTime));
	self->m_maxClipReloadTime = ceilf(ConvertDurationFromMsecsToFrames((Real)maxTime));
}

//-------------------------------------------------------------------------------------------------
/// There can be several. Each one is added.
/*static*/ void WeaponTemplate::parseLinearTarget( INI* ini, void *instance, void * /*store*/, const void* /*userData*/ )
{
	WeaponLinearTarget target;
	target.x = INI::scanReal(ini->getNextSubToken("X"));
	target.y = INI::scanReal(ini->getNextSubToken("Y"));
	target.t = INI::scanInt(ini->getNextSubToken("T"));
	((WeaponTemplate*)instance)->m_linearTargets.push_back(target);
}

//-------------------------------------------------------------------------------------------------
/// For weapons that override others, which begin with the nuggets of these.
/*static*/ void WeaponTemplate::parseClearNuggets( INI* /*ini*/, void *instance, void * /*store*/, const void* /*userData*/ )
{
	((WeaponTemplate*)instance)->clearNuggets();
}
