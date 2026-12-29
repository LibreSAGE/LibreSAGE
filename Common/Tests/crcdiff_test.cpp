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

// Tests of the helpers of CRCDiff: the expansion of ((KEY)) tokens in its HTML templates,
// and the parsing of key=value lists.

#include <gtest/gtest.h>

#include "expander.h"
#include "KVPair.h"
#include "misc.h"

TEST(Expander, ReplacesKnownTokens)
{
	Expander e("((", "))");
	e.addExpansion("LEFTCLASS", "same");
	e.addExpansion("LEFTLINE", "CRC 1234");

	std::string out;
	e.expand("<td class=\"((LEFTCLASS))\">((LEFTLINE))</td>", out);
	EXPECT_EQ(out, "<td class=\"same\">CRC 1234</td>");
}

TEST(Expander, ExpandsRecursively)
{
	Expander e("((", "))");
	e.addExpansion("ROW", "[((CELL))]");
	e.addExpansion("CELL", "x");

	std::string out;
	e.expand("((ROW))((ROW))", out);
	EXPECT_EQ(out, "[x][x]");
}

TEST(Expander, KeepsOrStripsUnknownTokens)
{
	Expander e("((", "))");
	std::string out;
	e.expand("a((UNKNOWN))b", out);
	EXPECT_EQ(out, "a((UNKNOWN))b");

	e.expand("a((UNKNOWN))b", out, true);
	EXPECT_EQ(out, "ab");
}

TEST(Expander, LeavesTextWithoutTokensAlone)
{
	Expander e("((", "))");
	std::string out;
	e.expand("plain text", out);
	EXPECT_EQ(out, "plain text");
}

TEST(Expander, LeavesAnUnterminatedTokenAlone)
{
	// No right marker after the left one (the search result is npos, which does not fit
	// an unsigned int on 64-bit).
	Expander e("((", "))");
	e.addExpansion("NAME", "value");
	std::string out;
	e.expand("x ((NAME))  y ((NAME", out);
	EXPECT_EQ(out, "x value  y ((NAME");
}

TEST(KVPair, ParsesPairs)
{
	KVPairClass kv("frame=12, index = 3,name=Alpha", ",");

	int frame = 0;
	EXPECT_TRUE(kv.getInt("frame", frame));
	EXPECT_EQ(frame, 12);

	unsigned int index = 0;
	EXPECT_TRUE(kv.getUnsignedInt("index", index));
	EXPECT_EQ(index, 3u);

	std::string name;
	EXPECT_TRUE(kv.getString("name", name));
	EXPECT_EQ(name, "Alpha");
}

TEST(KVPair, ParsesASinglePair)
{
	// No delimiter at all (the search result is npos, which does not fit an unsigned int
	// on 64-bit).
	KVPairClass kv("crc=DEADBEEF", ",");
	EXPECT_EQ(kv.getStringVal("crc"), "DEADBEEF");
}

TEST(KVPair, EmptyInput)
{
	// Nothing but delimiters: trimming finds no position (npos, which does not fit an
	// unsigned int on 64-bit).
	KVPairClass empty("", ",");
	EXPECT_EQ(empty.getStringVal("a"), "");
	KVPairClass commas(",,", ",");
	EXPECT_EQ(commas.getStringVal("a"), "");
}

TEST(KVPair, MissingKeys)
{
	KVPairClass kv("a=1", ",");
	int value = 42;
	EXPECT_FALSE(kv.getInt("b", value));
	EXPECT_EQ(value, 42);
	EXPECT_EQ(kv.getStringVal("b"), "");
}

TEST(KVPair, IntToString)
{
	EXPECT_EQ(intToString(0), "0");
	EXPECT_EQ(intToString(7), "7");
	EXPECT_EQ(intToString(1234), "1234");
	EXPECT_EQ(intToString(-56), "-56");
}
