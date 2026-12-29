/*
**	Command & Conquer Generals(tm)
**	Command & Conquer Generals Zero Hour(tm)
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

// The bit masks of the engine with one bit per value of an enumeration: the first value is 0, and
// each value must have a bit of its own on every platform.

#include <gtest/gtest.h>

#include "Lib/BaseType.h"
#include "Common/GameCommon.h"
#include "GameLogic/Damage.h"

namespace
{

// Tests the bits of the values from 0 to count - 1.
template <class Value, class Flags>
void testFlags(int count, Bool (*get)(Flags, Value), Flags (*set)(Flags, Value), Flags (*clear)(Flags, Value))
{
	for (int i = 0; i < count; ++i)
	{
		const Flags only = set(0, Value(i));
		const Flags others = clear(0xffffffff, Value(i));
		EXPECT_EQ(others, ~only) << i;
		for (int j = 0; j < count; ++j)
		{
			EXPECT_EQ(get(only, Value(j)) != 0, i == j) << i << " " << j;
			EXPECT_EQ(get(others, Value(j)) != 0, i != j) << i << " " << j;
		}
	}
}

} // namespace

TEST(Flags, DeathTypes)
{
	testFlags<DeathType, DeathTypeFlags>(DEATH_NUM_TYPES, getDeathTypeFlag, setDeathTypeFlag, clearDeathTypeFlag);
}

TEST(Flags, VeterancyLevels)
{
	testFlags<VeterancyLevel, VeterancyLevelFlags>(LEVEL_COUNT, getVeterancyLevelFlag, setVeterancyLevelFlag, clearVeterancyLevelFlag);
}

#ifdef RTS_GAME_GENERALS
// Zero Hour has more damage types than an integer has bits, and uses BitFlags for them.
TEST(Flags, DamageTypes)
{
	testFlags<DamageType, DamageTypeFlags>(DAMAGE_NUM_TYPES, getDamageTypeFlag, setDamageTypeFlag, clearDamageTypeFlag);
}
#endif
