/*
**	Command & Conquer Generals(tm)
**	Command & Conquer Generals Zero Hour(tm)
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

// The string library (Common/Libraries/Source/string): AsciiString and UnicodeString share their
// text until one of them changes it.

#include <gtest/gtest.h>

#include <string>
#include <thread>

#include "Common/AsciiString.h"
#include "Common/UnicodeString.h"

TEST(AsciiStringTest, EmptyStrings)
{
	AsciiString text;
	EXPECT_TRUE(text.isEmpty());
	EXPECT_EQ(text.getLength(), 0);
	EXPECT_STREQ(text.str(), "");

	text = "tank";
	EXPECT_TRUE(text.isNotEmpty());
	text.clear();
	EXPECT_TRUE(text.isEmpty());
	EXPECT_TRUE(AsciiString("").isEmpty());
	EXPECT_TRUE(AsciiString::TheEmptyString.isEmpty());
}

TEST(AsciiStringTest, CopiesShareTheTextUntilOneChanges)
{
	AsciiString first("tank");
	AsciiString second(first);
	EXPECT_EQ(first.str(), second.str());

	second.concat("er");
	EXPECT_STREQ(first.str(), "tank");
	EXPECT_STREQ(second.str(), "tanker");

	second = first;
	EXPECT_EQ(first.str(), second.str());
	second.removeLastChar();
	EXPECT_STREQ(first.str(), "tank");
	EXPECT_STREQ(second.str(), "tan");
}

TEST(AsciiStringTest, AddsToItself)
{
	AsciiString text("ab");
	text.concat(text);
	EXPECT_STREQ(text.str(), "abab");
	text.concat('c');
	EXPECT_STREQ(text.str(), "ababc");
	EXPECT_EQ(text.getLength(), 5);
	EXPECT_EQ(text.getCharAt(4), 'c');
}

TEST(AsciiStringTest, TrimsAndLowers)
{
	AsciiString text(" \t GLA Technical \r\n");
	text.trim();
	EXPECT_STREQ(text.str(), "GLA Technical");
	text.toLower();
	EXPECT_STREQ(text.str(), "gla technical");

	text = "  \t ";
	text.trim();
	EXPECT_TRUE(text.isEmpty());
}

TEST(AsciiStringTest, Formats)
{
	AsciiString text;
	text.format("%s_%02d", "Tank", 7);
	EXPECT_STREQ(text.str(), "Tank_07");
	text.format("%s!", text.str());
	EXPECT_STREQ(text.str(), "Tank_07!");
}

TEST(AsciiStringTest, ThrowsWhenTheFormattedTextIsTooLong)
{
	const std::string tooLong(AsciiString::MAX_FORMAT_BUF_LEN + 1, 'x');
	AsciiString text("old");
	EXPECT_ANY_THROW(text.format("%s", tooLong.c_str()));
	EXPECT_STREQ(text.str(), "old");
}

TEST(AsciiStringTest, Compares)
{
	const AsciiString text("Tank");
	EXPECT_EQ(text.compare("Tank"), 0);
	EXPECT_NE(text.compare("tank"), 0);
	EXPECT_EQ(text.compareNoCase("tANK"), 0);
	EXPECT_LT(AsciiString("a").compare("b"), 0);
	EXPECT_GT(AsciiString("b").compare("a"), 0);
	EXPECT_TRUE(AsciiString("a") < AsciiString("b"));
	EXPECT_TRUE(text == AsciiString("Tank"));
}

TEST(AsciiStringTest, FindsStartsAndEnds)
{
	const AsciiString path("Data\\INI\\Weapon.ini");
	EXPECT_STREQ(path.find('\\'), "\\INI\\Weapon.ini");
	EXPECT_STREQ(path.reverseFind('\\'), "\\Weapon.ini");
	EXPECT_EQ(path.find('?'), (const char *)NULL);

	EXPECT_TRUE(path.startsWith("Data"));
	EXPECT_FALSE(path.startsWith("data"));
	EXPECT_TRUE(path.startsWithNoCase("data"));
	EXPECT_TRUE(path.endsWith(".ini"));
	EXPECT_FALSE(path.endsWith(".INI"));
	EXPECT_TRUE(path.endsWithNoCase(".INI"));
	EXPECT_TRUE(path.startsWith(""));
	EXPECT_FALSE(AsciiString("ini").endsWith("Weapon.ini"));
}

TEST(AsciiStringTest, TakesTokensFromTheFront)
{
	AsciiString text("  one two\tthree ");
	AsciiString token;
	ASSERT_TRUE(text.nextToken(&token));
	EXPECT_STREQ(token.str(), "one");
	ASSERT_TRUE(text.nextToken(&token));
	EXPECT_STREQ(token.str(), "two");
	ASSERT_TRUE(text.nextToken(&token));
	EXPECT_STREQ(token.str(), "three");
	EXPECT_FALSE(text.nextToken(&token));
	EXPECT_TRUE(token.isEmpty());

	text = "M=map;C=5";
	ASSERT_TRUE(text.nextToken(&token, ";"));
	EXPECT_STREQ(token.str(), "M=map");
	ASSERT_TRUE(text.nextToken(&token, ";"));
	EXPECT_STREQ(token.str(), "C=5");
}

TEST(AsciiStringTest, KnowsNone)
{
	EXPECT_TRUE(AsciiString("none").isNone());
	EXPECT_TRUE(AsciiString("NONE").isNone());
	EXPECT_FALSE(AsciiString("").isNone());
	EXPECT_TRUE(AsciiString("nonesuch").isNotNone());
}

TEST(AsciiStringTest, GivesABufferOfItsOwn)
{
	AsciiString first("tank");
	AsciiString second(first);
	strcpy(second.getBufferForRead(8), "aircraft");
	EXPECT_STREQ(first.str(), "tank");
	EXPECT_STREQ(second.str(), "aircraft");
}

TEST(UnicodeStringTest, CopiesShareTheTextUntilOneChanges)
{
	UnicodeString first(L"tank");
	UnicodeString second(first);
	EXPECT_EQ(first.str(), second.str());

	second.concat(L"er");
	EXPECT_EQ(first.compare(L"tank"), 0);
	EXPECT_EQ(second.compare(L"tanker"), 0);
	EXPECT_EQ(second.getLength(), 6);

	second.clear();
	EXPECT_TRUE(second.isEmpty());
	EXPECT_EQ(first.getLength(), 4);
}

TEST(UnicodeStringTest, TrimsFormatsAndCompares)
{
	UnicodeString text(L"  Tank \n");
	text.trim();
	EXPECT_EQ(text.compare(L"Tank"), 0);
	EXPECT_NE(text.compare(L"tank"), 0);
	EXPECT_EQ(text.compareNoCase(L"tANK"), 0);
	text.removeLastChar();
	EXPECT_EQ(text.compare(L"Tan"), 0);

	text.format(L"%d of %02d", 3, 8);
	EXPECT_EQ(text.compare(L"3 of 08"), 0);
}

TEST(UnicodeStringTest, TakesTokensFromTheFront)
{
	UnicodeString text(L"one,two");
	UnicodeString token;
	ASSERT_TRUE(text.nextToken(&token, L","));
	EXPECT_EQ(token.compare(L"one"), 0);
	ASSERT_TRUE(text.nextToken(&token, L","));
	EXPECT_EQ(token.compare(L"two"), 0);
	EXPECT_FALSE(text.nextToken(&token, L","));
}

// The functions of StringBase that only AsciiString had before.
TEST(UnicodeStringTest, HasTheFunctionsOfAsciiString)
{
	UnicodeString text(L"Data\\Map.str");
	EXPECT_TRUE(text.startsWith(UnicodeString(L"Data")));
	EXPECT_FALSE(text.startsWith(UnicodeString(L"data")));
	EXPECT_TRUE(text.startsWithNoCase(UnicodeString(L"data")));
	EXPECT_TRUE(text.endsWithNoCase(UnicodeString(L".STR")));
	EXPECT_EQ(text.find('\\'), text.str() + 4);
	EXPECT_EQ(text.reverseFind('a'), text.str() + 6);
	text.toLower();
	EXPECT_EQ(text.compare(L"data\\map.str"), 0);
	EXPECT_TRUE(UnicodeString(L"NONE").isNone());
}

// The last copy frees the text, whatever thread it is in.
TEST(UnicodeStringTest, CopiesInSeveralThreads)
{
	UnicodeString wide(L"tank");
	AsciiString text("tank");
	auto copy = [&]() {
		for (int i = 0; i < 100000; ++i) {
			UnicodeString wideCopy(wide), wideOther;
			wideOther = wideCopy;
			AsciiString textCopy(text), textOther;
			textOther = textCopy;
		}
	};
	std::thread first(copy), second(copy);
	first.join();
	second.join();

	const WideChar *before = wide.str();
	wide.removeLastChar();	// makes a copy of the text if another string has it
	EXPECT_EQ(wide.str(), before);
	EXPECT_EQ(wide.compare(L"tan"), 0);
	const char *textBefore = text.str();
	text.removeLastChar();
	EXPECT_EQ(text.str(), textBefore);
}

TEST(UnicodeStringTest, TranslatesAsciiBothWays)
{
	UnicodeString wide;
	wide.translate(AsciiString("Tank 7"));
	EXPECT_EQ(wide.compare(L"Tank 7"), 0);

	AsciiString text;
	text.translate(wide);
	EXPECT_STREQ(text.str(), "Tank 7");
}
