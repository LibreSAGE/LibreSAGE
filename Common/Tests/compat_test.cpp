/*
**	Command & Conquer Generals(tm)
**	Command & Conquer Generals Zero Hour(tm)
**	Copyright 2025 Electronic Arts Inc.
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

// Tests of BaseType.h and the compatibility headers it includes (Common/Compat): the type
// sizes the code relies on, and the replacements for Visual C++ functions and intrinsics.

#include <gtest/gtest.h>

#include "Lib/BaseType.h"

#include <string.h>

TEST(BaseType, FixedSizes)
{
	EXPECT_EQ(sizeof(Byte), 1u);
	EXPECT_EQ(sizeof(UnsignedByte), 1u);
	EXPECT_EQ(sizeof(Short), 2u);
	EXPECT_EQ(sizeof(UnsignedShort), 2u);
	EXPECT_EQ(sizeof(Int), 4u);
	EXPECT_EQ(sizeof(UnsignedInt), 4u);
	EXPECT_EQ(sizeof(Int64), 8u);
	EXPECT_EQ(sizeof(UnsignedInt64), 8u);
	EXPECT_EQ(sizeof(Real), 4u);
}

TEST(BaseType, PointerSizedIntegers)
{
	EXPECT_EQ(sizeof(IntPtr), sizeof(void *));
	EXPECT_EQ(sizeof(UnsignedIntPtr), sizeof(void *));

	// A pointer survives the round trip through the integer type.
	int value = 0;
	int *p = &value;
	UnsignedIntPtr bits = (UnsignedIntPtr)p;
	EXPECT_EQ((int *)bits, p);

	// Pointer differences of more than 4 GB fit (64-bit).
	if (sizeof(void *) == 8)
	{
		IntPtr big = (IntPtr)1 << 40;
		EXPECT_GT(big, (IntPtr)0xFFFFFFFFu);
	}
}

TEST(BaseType, SignedAndUnsigned64)
{
	Int64 minusOne = -1;
	UnsignedInt64 allBits = (UnsignedInt64)minusOne;
	EXPECT_EQ(allBits, 0xFFFFFFFFFFFFFFFFull);
	EXPECT_LT(minusOne, (Int64)0);
}

TEST(StringCompat, CaseInsensitiveCompare)
{
	EXPECT_EQ(stricmp("RefPack", "REFPACK"), 0);
	EXPECT_EQ(stricmp("abc", "ABC"), 0);
	EXPECT_LT(stricmp("abc", "abd"), 0);
	EXPECT_GT(stricmp("abd", "ABC"), 0);
	EXPECT_EQ(strnicmp("GeneralsMD", "generals", 8), 0);
	EXPECT_NE(strnicmp("GeneralsMD", "generals", 9), 0);
	EXPECT_EQ(_stricmp("Zero Hour", "zero hour"), 0);
	EXPECT_EQ(_strnicmp("Zero Hour", "ZERO", 4), 0);
}

TEST(IntrinCompat, TimeStampCounterDoesNotGoBackwards)
{
	uint64_t previous = __rdtsc();
	for (int i = 0; i < 1000; ++i)
	{
		uint64_t now = __rdtsc();
		EXPECT_GE(now, previous);
		previous = now;
	}
}

TEST(IntrinCompat, CpuidVendor)
{
	if (!cpuid_available())
	{
		GTEST_SKIP() << "no CPUID on this processor";
	}

	// Leaf 0: the highest leaf in eax, the vendor in ebx, edx, ecx ("GenuineIntel", ...).
	unsigned regs[4] = {0, 0, 0, 0};
	cpuid_compat(regs, 0);
	char vendor[13];
	memcpy(vendor + 0, &regs[1], 4);
	memcpy(vendor + 4, &regs[3], 4);
	memcpy(vendor + 8, &regs[2], 4);
	vendor[12] = '\0';
	EXPECT_GE(regs[0], 1u);
	EXPECT_EQ(strlen(vendor), 12u);
}

TEST(FpuCompat, FloatBits)
{
	EXPECT_EQ(fpu_float_bits(1.0f), 0x3F800000u);
	EXPECT_EQ(fpu_float_bits(-2.0f), 0xC0000000u);
	EXPECT_EQ(fpu_bits_float(0x40490FDBu), 3.14159274f);
}

TEST(FpuCompat, RoundsToNearestEven)
{
	// The default rounding of the FPU and of SSE: to nearest, ties to even.
	EXPECT_EQ(fpu_float_to_int(1.4f), 1);
	EXPECT_EQ(fpu_float_to_int(1.6f), 2);
	EXPECT_EQ(fpu_float_to_int(2.5f), 2);
	EXPECT_EQ(fpu_float_to_int(3.5f), 4);
	EXPECT_EQ(fpu_float_to_int(-2.5f), -2);
	EXPECT_EQ(fpu_double_to_int(-1.5), -2);
	EXPECT_EQ(fpu_double_to_int(1000000.49), 1000000);
}
