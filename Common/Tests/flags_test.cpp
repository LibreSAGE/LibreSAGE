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
#include "Common/ObjectStatusTypes.h"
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

TEST(Flags, DamageTypes)
{
	for (int i = 0; i < DAMAGE_NUM_TYPES; ++i)
	{
		DamageTypeFlags all;
		SET_ALL_DAMAGE_TYPE_BITS(all);
		const DamageTypeFlags only = setDamageTypeFlag(DAMAGE_TYPE_FLAGS_NONE, DamageType(i));
		const DamageTypeFlags others = clearDamageTypeFlag(all, DamageType(i));
		for (int j = 0; j < DAMAGE_NUM_TYPES; ++j)
		{
			EXPECT_EQ(getDamageTypeFlag(only, DamageType(j)) != 0, i == j) << i << " " << j;
			EXPECT_EQ(getDamageTypeFlag(others, DamageType(j)) != 0, i != j) << i << " " << j;
		}
	}
}

// Modules take their default from this value while the INI files are read. Generals has all types in
// it from the start, Zero Hour only after initDamageTypeFlags().
TEST(Flags, AllDamageTypesAtStart)
{
#ifdef RTS_GAME_GENERALS
	EXPECT_EQ(DAMAGE_TYPE_FLAGS_ALL.count(), int(DAMAGE_NUM_TYPES));
#else
	EXPECT_EQ(DAMAGE_TYPE_FLAGS_ALL.count(), 0);
#endif
}

// The numbers are those of the original Generals, which kept the status in an integer. They are in
// its savegames, and in those of the first versions of Zero Hour.
TEST(Flags, ObjectStatusAsInteger)
{
	const int first = OBJECT_STATUS_NONE + 1;
	EXPECT_EQ(MAKE_OBJECT_STATUS_MASK(OBJECT_STATUS_DESTROYED).getAsUnsignedInt(first), 1U << 0);
	EXPECT_EQ(MAKE_OBJECT_STATUS_MASK(OBJECT_STATUS_UNDER_CONSTRUCTION).getAsUnsignedInt(first), 1U << 2);
	EXPECT_EQ(MAKE_OBJECT_STATUS_MASK(OBJECT_STATUS_STEALTHED).getAsUnsignedInt(first), 1U << 15);
	EXPECT_EQ(MAKE_OBJECT_STATUS_MASK(OBJECT_STATUS_IS_CARBOMB).getAsUnsignedInt(first), 1U << 27);

	ObjectStatusMaskType status = MAKE_OBJECT_STATUS_MASK(OBJECT_STATUS_SOLD);
	status.setFromUnsignedInt((1U << 1) | (1U << 27), first);
	EXPECT_EQ(status.count(), 2);
	EXPECT_TRUE(status.test(OBJECT_STATUS_CAN_ATTACK));
	EXPECT_TRUE(status.test(OBJECT_STATUS_IS_CARBOMB));
}

// Generals saves the damage types of a weapon set with the first type in the first bit.
TEST(Flags, DamageTypesAsInteger)
{
	DamageTypeFlags flags;
	flags.setFromUnsignedInt((1U << 0) | (1U << 31), 0);
	EXPECT_EQ(flags.count(), 2);
	EXPECT_TRUE(flags.test(0));
	EXPECT_TRUE(flags.test(31));
	EXPECT_EQ(flags.getAsUnsignedInt(0), 0x80000001U);
}
