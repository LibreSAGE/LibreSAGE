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

// The conversions from Real to integers and the angle of a vector (Common/GameMath.h), which each
// game has on its own.

#include <gtest/gtest.h>

#include "PreRTS.h"

#include "Common/GameMath.h"

namespace
{

Real angleOf(Real x, Real y)
{
	Coord2D v;
	v.x = x;
	v.y = y;
	return toAngle(v);
}

TEST(GameMath, ConversionsCutOffTheFraction)
{
	EXPECT_EQ(REAL_TO_INT(2.75f), 2);
	EXPECT_EQ(REAL_TO_INT(-2.75f), -2);
	EXPECT_EQ(REAL_TO_SHORT(-300.5f), -300);
	EXPECT_EQ(REAL_TO_UNSIGNEDINT(70000.9f), 70000u);
	EXPECT_EQ(REAL_TO_UNSIGNEDBYTE(200.9f), 200);
}

TEST(GameMath, CeilAndFloor)
{
	EXPECT_EQ(REAL_TO_INT_CEIL(2.25f), 3);
	EXPECT_EQ(REAL_TO_INT_CEIL(-2.25f), -2);
	EXPECT_EQ(REAL_TO_INT_FLOOR(2.25f), 2);
	EXPECT_EQ(REAL_TO_INT_FLOOR(-2.25f), -3);
}

TEST(GameMath, AngleStartsAtTheXAxis)
{
	EXPECT_NEAR(angleOf(5.0f, 0.0f), 0.0f, 0.001f);
	EXPECT_NEAR(angleOf(3.0f, 3.0f), PI / 4, 0.001f);
	EXPECT_NEAR(angleOf(0.0f, 2.0f), PI / 2, 0.001f);
	EXPECT_NEAR(angleOf(-1.0f, 0.0f), PI, 0.001f);
	EXPECT_NEAR(angleOf(0.0f, -2.0f), -PI / 2, 0.001f);
}

TEST(GameMath, NoVectorHasNoAngle)
{
	EXPECT_EQ(angleOf(0.0f, 0.0f), 0.0f);
}

}  // namespace
