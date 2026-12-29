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

// Tests of Wstring, the string class of Westwood's wlib (mangler and matchbot).

#include <gtest/gtest.h>

#include "wstring.h"

#include <string.h>

TEST(Wstring, SetAndCat)
{
	Wstring s;
	EXPECT_STREQ(s.get(), "");
	s.set((char *)"Command");
	s.cat((char *)" & ");
	s.cat((char *)"Conquer");
	EXPECT_STREQ(s.get(), "Command & Conquer");
	EXPECT_EQ(s.length(), strlen("Command & Conquer"));
}

TEST(Wstring, Replace)
{
	// replace() measures the text before each match by subtracting pointers, which must not
	// be truncated to 32 bits.
	Wstring s((char *)"one two one three one");
	EXPECT_TRUE(s.replace((char *)"one", (char *)"1"));
	EXPECT_STREQ(s.get(), "1 two 1 three 1");

	Wstring t((char *)"no match here");
	EXPECT_TRUE(t.replace((char *)"xyz", (char *)"abc"));
	EXPECT_STREQ(t.get(), "no match here");
}

TEST(Wstring, CaseAndSpaces)
{
	Wstring s((char *)"Zero Hour");
	s.toUpper();
	EXPECT_STREQ(s.get(), "ZERO HOUR");
	s.toLower();
	EXPECT_STREQ(s.get(), "zero hour");
	s.removeSpaces();
	EXPECT_STREQ(s.get(), "zerohour");
}

TEST(Wstring, InsertAndRemove)
{
	Wstring s((char *)"Generals");
	EXPECT_TRUE(s.insert((char *)"C&C ", 0));
	EXPECT_STREQ(s.get(), "C&C Generals");
	s.remove(0, 4);
	EXPECT_STREQ(s.get(), "Generals");
	EXPECT_TRUE(s.truncate((uint32)3));
	EXPECT_STREQ(s.get(), "Gen");
}

TEST(Wstring, BeautifyNumber)
{
	Wstring s((char *)"1234567");
	EXPECT_TRUE(s.beautifyNumber());
	EXPECT_STREQ(s.get(), "1,234,567");
}

TEST(Wstring, GetLine)
{
	Wstring text((char *)"first\nsecond\n");
	Wstring line;
	// A line keeps its newline.
	sint32 next = text.getLine(0, line);
	EXPECT_STREQ(line.get(), "first\n");
	text.getLine(next, line);
	EXPECT_STREQ(line.get(), "second\n");
}
