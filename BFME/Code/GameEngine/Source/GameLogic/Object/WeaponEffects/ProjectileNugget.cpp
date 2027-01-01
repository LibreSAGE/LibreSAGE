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

// FILE: ProjectileNugget.cpp /////////////////////////////////////////////////////////////////////
// Desc:   The part of a weapon that launches a projectile
///////////////////////////////////////////////////////////////////////////////////////////////////

// INCLUDES ///////////////////////////////////////////////////////////////////////////////////////
#include "PreRTS.h"	// This must go first in EVERY cpp file int the GameEngine

#include "GameLogic/Weapon.h"

#include <ini/INI.h>

//-------------------------------------------------------------------------------------------------
class ProjectileNugget : public WeaponEffectNugget
{
	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE(ProjectileNugget, "ProjectileNugget")
public:

	ProjectileNugget()
	{
	}

	static void parse(INI *ini, void *instance, void * /*store*/, const void * /*userData*/)
	{
		static const FieldParse myFieldParse[] =
		{
			{ "WarheadTemplateName",					INI::parseAsciiString,							NULL, offsetof( ProjectileNugget, m_warheadTemplateName ) },
			{ "ProjectileTemplateName",				INI::parseAsciiString,							NULL, offsetof( ProjectileNugget, m_projectileTemplateName ) },
			{ NULL, NULL, NULL, 0 }
		};

		parseNugget(ini, instance, newInstance(ProjectileNugget), myFieldParse);
	}

private:

	/// @todo only read so far
	AsciiString		m_warheadTemplateName;		///< the weapon that the projectile fires when it hits
	AsciiString		m_projectileTemplateName;
};
EMPTY_DTOR(ProjectileNugget)

//-------------------------------------------------------------------------------------------------
/*static*/ void WeaponTemplate::parseProjectileNugget( INI* ini, void *instance, void *store, const void* userData )
{
	ProjectileNugget::parse(ini, instance, store, userData);
}
