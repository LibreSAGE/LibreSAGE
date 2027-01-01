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

// FILE: DamageNugget.cpp /////////////////////////////////////////////////////////////////////////
// Desc:   The part of a weapon that does damage
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine

#define DEFINE_DAMAGEFXTYPE_NAMES

#include "GameLogic/Weapon.h"

#include <ini/INI.h>

// These differ from Zero Hour's, see Damage.h.
static const char *const DamageTypeNames[] =
{
	"FORCE", "CRUSH", "SLASH", "PIERCE", "SIEGE", "STRUCTURAL", "FLAME", "HEALING", "UNRESISTABLE",
	"WATER", "PENALTY", "FALLING", "TOPPLING", "REFLECTED", "PASSENGER", "MAGIC", "CHOP", "HERO",
	"SPECIALIST", "URUK", "HERO_RANGED", "FLY_INTO", "UNDEFINED", NULL
};

static const char *const DeathTypeNames[] =
{
	"NORMAL", "NONE", "CRUSHED", "BURNED", "EXPLODED", "POISONED", "TOPPLED", "FLOODED", "SUICIDED",
	"LASERED", "DETONATED", "SPLATTED", "POISONED_BETA", "EXTRA_2", "EXTRA_3", "EXTRA_4", "EXTRA_5",
	"EXTRA_6", "EXTRA_7", "EXTRA_8", "KNOCKBACK", "SUPERNATURAL", "FADED", NULL
};

//-------------------------------------------------------------------------------------------------
class DamageNugget : public WeaponEffectNugget
{
	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE(DamageNugget, "DamageNugget")
public:

	DamageNugget() :
		m_damage(0.0f),
		m_acceptDamageAdd(TRUE),
		m_radius(0.0f),
		m_damageArc(PI),
		m_damageMaxHeight(-1.0f),
		m_delayTime(0),
		m_damageType(22),		// UNDEFINED
		m_deathType(0),
		m_damageFXType(DAMAGEFXTYPE_UNDEFINED),
		m_damageSpeed(0.0f)
	{
	}

	static void parse(INI *ini, void *instance, void * /*store*/, const void * /*userData*/)
	{
		static const FieldParse myFieldParse[] =
		{
			{ "Damage",												INI::parseReal,											NULL, offsetof( DamageNugget, m_damage ) },
			{ "AcceptDamageAdd",							INI::parseBool,											NULL, offsetof( DamageNugget, m_acceptDamageAdd ) },
			{ "Radius",												INI::parseReal,											NULL, offsetof( DamageNugget, m_radius ) },
			{ "DamageArc",										INI::parseAngleReal,								NULL, offsetof( DamageNugget, m_damageArc ) },
			{ "DamageMaxHeight",							INI::parseReal,											NULL, offsetof( DamageNugget, m_damageMaxHeight ) },
			{ "DelayTime",										INI::parseDurationUnsignedInt,			NULL, offsetof( DamageNugget, m_delayTime ) },
			{ "DamageType",										INI::parseIndexList,								DamageTypeNames, offsetof( DamageNugget, m_damageType ) },
			{ "DeathType",										INI::parseIndexList,								DeathTypeNames, offsetof( DamageNugget, m_deathType ) },
			{ "DamageFXType",									INI::parseIndexList,								TheDamageFXTypeNames, offsetof( DamageNugget, m_damageFXType ) },
			{ "DamageScalar",									parseDamageScalar,									NULL, offsetof( DamageNugget, m_damageScalars ) },
			{ "DamageSpeed",									INI::parseVelocityReal,							NULL, offsetof( DamageNugget, m_damageSpeed ) },
			{ "LostLeadershipUselessAgainst",	INI::parseAsciiStringVector,				NULL, offsetof( DamageNugget, m_lostLeadershipUselessAgainst ) },
			{ NULL, NULL, NULL, 0 }
		};

		parseNugget(ini, instance, newInstance(DamageNugget), myFieldParse);
	}

private:

	/// The damage to some types of object, such as "50% NONE +STRUCTURE"
	struct DamageScalar
	{
		Real											scalar;
		std::vector<AsciiString>	objectFilter;		///< the types of object it names, see ObjectFilter.cpp
	};

	/// There can be several. Each one is added.
	static void parseDamageScalar(INI *ini, void * /*instance*/, void *store, const void * /*userData*/)
	{
		DamageScalar scalar;
		scalar.scalar = INI::scanPercentToReal(ini->getNextToken());
		INI::parseAsciiStringVector(ini, NULL, &scalar.objectFilter, NULL);
		((std::vector<DamageScalar>*)store)->push_back(scalar);
	}

private:

	/// @todo only read so far
	Real					m_damage;
	Bool					m_acceptDamageAdd;
	Real					m_radius;
	Real					m_damageArc;		///< to each side
	Real					m_damageMaxHeight;
	UnsignedInt		m_delayTime;
	Int						m_damageType;		///< see DamageTypeNames
	Int						m_deathType;		///< see DeathTypeNames
	Int						m_damageFXType;		///< see TheDamageFXTypeNames
	std::vector<DamageScalar>	m_damageScalars;
	Real					m_damageSpeed;
	std::vector<AsciiString>	m_lostLeadershipUselessAgainst;		///< KindOf names
};
EMPTY_DTOR(DamageNugget)

//-------------------------------------------------------------------------------------------------
/*static*/ void WeaponTemplate::parseDamageNugget( INI* ini, void *instance, void *store, const void* userData )
{
	DamageNugget::parse(ini, instance, store, userData);
}
