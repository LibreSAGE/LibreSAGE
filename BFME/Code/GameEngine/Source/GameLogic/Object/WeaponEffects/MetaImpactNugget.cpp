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

// FILE: MetaImpactNugget.cpp /////////////////////////////////////////////////////////////////////
// Desc:   The part of a weapon that throws objects around
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine

#include "GameLogic/Weapon.h"

#include <ini/INI.h>

//-------------------------------------------------------------------------------------------------
class MetaImpactNugget : public WeaponEffectNugget
{
	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE(MetaImpactNugget, "MetaImpactNugget")
public:

	MetaImpactNugget() :
		m_shockWaveAmount(0.0f),
		m_shockWaveRadius(0.0f),
		m_shockWaveArc(PI),
		m_shockWaveTaperOff(0.0f),
		m_shockWaveSpeed(0.0f),
		m_shockWaveZMult(1.0f),
		m_delayTime(0),
		m_invertShockWave(FALSE),
		m_flipDirection(FALSE),
		m_heroResist(0.0f)
	{
	}

	static void parse(INI *ini, void *instance, void * /*store*/, const void * /*userData*/)
	{
		static const FieldParse myFieldParse[] =
		{
			{ "ShockWaveAmount",							INI::parseVelocityReal,							NULL, offsetof( MetaImpactNugget, m_shockWaveAmount ) },
			{ "ShockWaveRadius",							INI::parseReal,											NULL, offsetof( MetaImpactNugget, m_shockWaveRadius ) },
			{ "ShockWaveArc",									INI::parseAngleReal,								NULL, offsetof( MetaImpactNugget, m_shockWaveArc ) },
			{ "ShockWaveTaperOff",						INI::parseReal,											NULL, offsetof( MetaImpactNugget, m_shockWaveTaperOff ) },
			{ "ShockWaveSpeed",								INI::parseVelocityReal,							NULL, offsetof( MetaImpactNugget, m_shockWaveSpeed ) },
			{ "ShockWaveZMult",								INI::parseReal,											NULL, offsetof( MetaImpactNugget, m_shockWaveZMult ) },
			{ "DelayTime",										INI::parseDurationUnsignedInt,			NULL, offsetof( MetaImpactNugget, m_delayTime ) },
			{ "InvertShockWave",							INI::parseBool,											NULL, offsetof( MetaImpactNugget, m_invertShockWave ) },
			{ "FlipDirection",								INI::parseBool,											NULL, offsetof( MetaImpactNugget, m_flipDirection ) },
			{ "HeroResist",										INI::parseReal,											NULL, offsetof( MetaImpactNugget, m_heroResist ) },
			{ NULL, NULL, NULL, 0 }
		};

		parseNugget(ini, instance, newInstance(MetaImpactNugget), myFieldParse);
	}

private:

	/// @todo only read so far
	Real					m_shockWaveAmount;
	Real					m_shockWaveRadius;
	Real					m_shockWaveArc;		///< to each side
	Real					m_shockWaveTaperOff;
	Real					m_shockWaveSpeed;
	Real					m_shockWaveZMult;
	UnsignedInt		m_delayTime;
	Bool					m_invertShockWave;
	Bool					m_flipDirection;
	Real					m_heroResist;
};
EMPTY_DTOR(MetaImpactNugget)

//-------------------------------------------------------------------------------------------------
/*static*/ void WeaponTemplate::parseMetaImpactNugget( INI* ini, void *instance, void *store, const void* userData )
{
	MetaImpactNugget::parse(ini, instance, store, userData);
}
