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

// The ini library (Common/Libraries/Source/ini): how it reads lines and values, and the blocks that
// programs register. The INI files go into a checksum, which replays and network games compare.

#include <gtest/gtest.h>

#include <SDL3/SDL_filesystem.h>
#include <SDL3/SDL_iostream.h>

#include <string>
#include <vector>

#include "PreRTS.h"

#include "Common/FileSystem.h"
#include "Common/INI.h"
#include "Common/INIBlockParsers.h"
#include <ini/INIException.h>
#include "Common/XferCRC.h"
#include "GameClient/Color.h"
#include <file/SDL3LocalFileSystem.h>

namespace
{

const char *const TEST_FILE = "ini_test.ini";

// Collects the lines as they go into the checksum.
class LineXfer : public XferCRC
{
public:
	std::vector<std::string> lines;

protected:
	virtual void xferImplementation(void *data, Int dataSize) { lines.push_back(std::string((const char *)data, dataSize)); }
};

const char *const NAMES[] = { "FIRST", "SECOND", "THIRD", NULL };
const LookupListRec LOOKUP[] = { { "LOW", 10 }, { "HIGH", 20 }, { NULL, 0 } };

struct Values
{
	Int integer;
	UnsignedInt unsignedInt;
	Short number;
	UnsignedByte byte;
	Real real;
	Real percent;
	Real angle;
	Bool yes;
	UnsignedInt bit;
	UnsignedInt bits;
	Int index;
	Int lookup;
	AsciiString text;
	AsciiString quoted;
	std::vector<AsciiString> texts;
	Coord3D position;
	RGBColor rgb;
	Color color;

	Values() : integer(0), unsignedInt(0), number(0), byte(0), real(0.0f), percent(0.0f), angle(0.0f), yes(FALSE), bit(0),
		bits(0), index(-1), lookup(0), color(0) {}
};

Values *theValues;
AsciiString theBlockName;
int theBlocks;

const FieldParse FIELDS[] =
{
	{ "Integer",		INI::parseInt,					NULL,			offsetof( Values, integer ) },
	{ "UnsignedInt",	INI::parseUnsignedInt,			NULL,			offsetof( Values, unsignedInt ) },
	{ "Short",			INI::parseShort,				NULL,			offsetof( Values, number ) },
	{ "Byte",			INI::parseUnsignedByte,			NULL,			offsetof( Values, byte ) },
	{ "Real",			INI::parseReal,					NULL,			offsetof( Values, real ) },
	{ "Percent",		INI::parsePercentToReal,		NULL,			offsetof( Values, percent ) },
	{ "Angle",			INI::parseAngleReal,			NULL,			offsetof( Values, angle ) },
	{ "Yes",			INI::parseBool,					NULL,			offsetof( Values, yes ) },
	{ "Bit",			INI::parseBitInInt32,			(void *)4,		offsetof( Values, bit ) },
	{ "Bits",			INI::parseBitString32,			NAMES,			offsetof( Values, bits ) },
	{ "Index",			INI::parseIndexList,			NAMES,			offsetof( Values, index ) },
	{ "Lookup",			INI::parseLookupList,			LOOKUP,			offsetof( Values, lookup ) },
	{ "Text",			INI::parseAsciiString,			NULL,			offsetof( Values, text ) },
	{ "Quoted",			INI::parseQuotedAsciiString,	NULL,			offsetof( Values, quoted ) },
	{ "Texts",			INI::parseAsciiStringVector,	NULL,			offsetof( Values, texts ) },
	{ "Position",		INI::parseCoord3D,				NULL,			offsetof( Values, position ) },
	{ "RGB",			INI::parseRGBColor,				NULL,			offsetof( Values, rgb ) },
	{ "Color",			INI::parseColorInt,				NULL,			offsetof( Values, color ) },
	{ NULL,				NULL,							NULL,			0 }
};

void parseTestBlock(INI *ini)
{
	++theBlocks;
	theBlockName = ini->getNextToken();
	ini->initFromINI(theValues, FIELDS);
}

BlockParse theTestBlocks[] =
{
	{ NULL, "IniTestBlock", parseTestBlock },
	{ NULL, NULL, NULL }
};

class IniTest : public ::testing::Test
{
protected:
	virtual void SetUp()
	{
		static bool registered = false;
		if (!registered)
			registerBlockParses(theTestBlocks);
		registered = true;
		m_linesEndWithSpace = theINILinesEndWithSpace;
		TheFileSystem = new FileSystem;
		TheLocalFileSystem = new SDL3LocalFileSystem;
		theValues = &m_values;
		theBlocks = 0;
	}
	virtual void TearDown()
	{
		INI::clearMacros();
		SDL_RemovePath(TEST_FILE);
		theValues = NULL;
		theBlockName.clear();
		delete TheLocalFileSystem;
		TheLocalFileSystem = NULL;
		delete TheFileSystem;
		TheFileSystem = NULL;
		theINILinesEndWithSpace = m_linesEndWithSpace;
	}

	void load(const std::string& content, Xfer *xfer = NULL)
	{
		ASSERT_TRUE(SDL_SaveFile(TEST_FILE, content.data(), content.size()));
		INI ini;
		ini.load(TEST_FILE, INI_LOAD_OVERWRITE, xfer);
	}
	void loadFields(const std::string& fields) { load("IniTestBlock Name\n" + fields + "\nEnd\n"); }

	std::vector<std::string> lines(const std::string& content)
	{
		LineXfer xfer;
		xfer.open("test");
		load(content, &xfer);
		return xfer.lines;
	}

	Values m_values;

private:
	Bool m_linesEndWithSpace;
};

} // namespace

TEST_F(IniTest, Numbers)
{
	loadFields("Integer = -12\nUnsignedInt = 4000000000\nShort = -3\nByte = 200\nReal = -1.25\nPercent = 50%\nAngle = 180");
	EXPECT_EQ(m_values.integer, -12);
	EXPECT_EQ(m_values.unsignedInt, 4000000000U);
	EXPECT_EQ(m_values.number, -3);
	EXPECT_EQ(m_values.byte, 200);
	EXPECT_EQ(m_values.real, -1.25f);
	EXPECT_EQ(m_values.percent, 0.5f);
	EXPECT_FLOAT_EQ(m_values.angle, PI);
}

TEST_F(IniTest, BoolsAndLists)
{
	loadFields("Yes = Yes\nBit = yes\nBits = FIRST THIRD\nIndex = second\nLookup = HIGH");
	EXPECT_TRUE(m_values.yes);
	EXPECT_EQ(m_values.bit, 4U);
	EXPECT_EQ(m_values.bits, 5U);
	EXPECT_EQ(m_values.index, 1);
	EXPECT_EQ(m_values.lookup, 20);

	loadFields("Bits = +SECOND -FIRST");
	EXPECT_EQ(m_values.bits, 6U);
	loadFields("Bits = NONE");
	EXPECT_EQ(m_values.bits, 0U);
}

TEST_F(IniTest, Texts)
{
	loadFields("Text = Plain\nQuoted = \"With two spaces\"\nTexts = One Two Three");
	EXPECT_STREQ(m_values.text.str(), "Plain");
	EXPECT_STREQ(m_values.quoted.str(), "With two spaces");
	ASSERT_EQ(m_values.texts.size(), 3U);
	EXPECT_STREQ(m_values.texts[2].str(), "Three");
}

TEST_F(IniTest, CoordinatesAndColors)
{
	loadFields("Position = X:1.5 Y:-2 Z:3\nRGB = R:255 G:0 B:51\nColor = R:1 G:2 B:3");
	EXPECT_EQ(m_values.position.x, 1.5f);
	EXPECT_EQ(m_values.position.y, -2.0f);
	EXPECT_EQ(m_values.position.z, 3.0f);
	EXPECT_EQ(m_values.rgb.red, 1.0f);
	EXPECT_EQ(m_values.rgb.green, 0.0f);
	EXPECT_FLOAT_EQ(m_values.rgb.blue, 0.2f);
	EXPECT_EQ(m_values.color, GameMakeColor(1, 2, 3, 255));
}

TEST_F(IniTest, BlocksCommentsAndLineEnds)
{
	load("; a comment\r\n\r\nIniTestBlock First ; one more\r\n  Integer=1;2\r\nEND\r\n\r\nIniTestBlock Second\nReal = 2\nend");
	EXPECT_EQ(theBlocks, 2);
	EXPECT_STREQ(theBlockName.str(), "Second");
	EXPECT_EQ(m_values.integer, 1);
	EXPECT_EQ(m_values.real, 2.0f);
}

// Everywhere a space can be. The checksum gets a space for each of them.
TEST_F(IniTest, Tabs)
{
	load("IniTestBlock\tName\t;\ta comment\r\n\tInteger\t=\t5\r\n\t \tBits\t= FIRST\tTHIRD\t\r\n\t\r\nEnd\t\r\n");
	EXPECT_EQ(theBlocks, 1);
	EXPECT_STREQ(theBlockName.str(), "Name");
	EXPECT_EQ(m_values.integer, 5);
	EXPECT_EQ(m_values.bits, 5U);
	EXPECT_EQ(lines("IniTestBlock\tName\nEnd"), lines("IniTestBlock Name\nEnd"));
}

// Larger than the read buffer, with lines across its end.
TEST_F(IniTest, LargeFile)
{
	std::string content;
	const int count = 2000;
	for (int i = 0; i < count; ++i)
		content += "IniTestBlock Block\n  Integer = " + std::to_string(i) + "\nEnd\n";
	load(content);
	EXPECT_EQ(theBlocks, count);
	EXPECT_EQ(m_values.integer, count - 1);
}

// Generals' reader left a space at the end of a line, which is in its checksum. Zero Hour's did not.
TEST_F(IniTest, LinesInTheChecksum)
{
	const std::string content = "IniTestBlock A\r\nReal = 1 ; comment\n\nEnd";

	theINILinesEndWithSpace = FALSE;
	std::vector<std::string> zeroHour = lines(content);
	theINILinesEndWithSpace = TRUE;
	std::vector<std::string> generals = lines(content);

	ASSERT_EQ(zeroHour.size(), 4U);
	EXPECT_EQ(zeroHour[0], "IniTestBlock A ");
	EXPECT_EQ(zeroHour[1], "Real = 1 ");
	EXPECT_EQ(zeroHour[2], "");
	EXPECT_EQ(zeroHour[3], "End");

	ASSERT_EQ(generals.size(), 4U);
	EXPECT_EQ(generals[0], "IniTestBlock A  ");
	EXPECT_EQ(generals[1], "Real = 1 ");
	EXPECT_EQ(generals[2], " ");
	EXPECT_EQ(generals[3], "End");
}

TEST_F(IniTest, TheGameChoosesItsChecksum)
{
	registerINIBlockParsers();
#ifdef RTS_GAME_GENERALS
	EXPECT_TRUE(theINILinesEndWithSpace);
#else
	EXPECT_FALSE(theINILinesEndWithSpace);
#endif
}

TEST_F(IniTest, FindsDeclarationsAndEnds)
{
	char declaration[] = "  Object  Tank  ";
	EXPECT_TRUE(INI::isDeclarationOfType("Object", "tank", declaration));
	EXPECT_FALSE(INI::isDeclarationOfType("Object", "Plane", declaration));
	EXPECT_STREQ(declaration, "  Object  Tank  ");
	char end[] = " end ";
	EXPECT_TRUE(INI::isEndOfBlock(end));
	char ending[] = "Ending ";
	EXPECT_FALSE(INI::isEndOfBlock(ending));
}

// These stop in the Debug and Internal builds.
#if !defined(_DEBUG) && !defined(_INTERNAL)
TEST_F(IniTest, Errors)
{
	EXPECT_ANY_THROW(load("NoSuchBlock Name\nEnd\n"));
	EXPECT_THROW(loadFields("NoSuchField = 1"), INIException);
	EXPECT_THROW(loadFields("Integer = text"), INIException);
	EXPECT_THROW(loadFields("Yes = maybe"), INIException);
	EXPECT_THROW(loadFields("Index = FOURTH"), INIException);
	EXPECT_THROW(loadFields("RGB = R:256 G:0 B:0"), INIException);
	EXPECT_THROW(load("IniTestBlock Name\nInteger = 1\n"), INIException);  // no End

	// The reader works again after an error.
	loadFields("Integer = 5");
	EXPECT_EQ(m_values.integer, 5);
}

// The Battle for Middle-earth: #define stands for a number or a Yes/No, also in files loaded later
TEST_F(IniTest, Macros)
{
	load("#define HEALTH 250\n#define SPEED -1.5\n#define SHARE 40%\n#define ALLOWED Yes\n");
	load("IniTestBlock Macros\n Integer = HEALTH\n UnsignedInt = HEALTH\n Real = SPEED\n Percent = SHARE\n Yes = ALLOWED\n Text = HEALTH\nEnd\n");
	EXPECT_EQ(m_values.integer, 250);
	EXPECT_EQ(m_values.unsignedInt, 250u);
	EXPECT_FLOAT_EQ(m_values.real, -1.5f);
	EXPECT_FLOAT_EQ(m_values.percent, 0.4f);
	EXPECT_TRUE(m_values.yes);
	EXPECT_STREQ(m_values.text.str(), "HEALTH");

	EXPECT_ANY_THROW(load("#define HEALTH 300\n"));	// twice
	EXPECT_ANY_THROW(load("#define EMPTY\n"));
	INI::clearMacros();
	EXPECT_ANY_THROW(load("IniTestBlock Macros\n Integer = HEALTH\nEnd\n"));
}

TEST_F(IniTest, KeepsTheFirstOfTwoEqualBlocks)
{
	static BlockParse again[] = { { NULL, "IniTestBlock", NULL }, { NULL, NULL, NULL } };
	registerBlockParses(again);
	loadFields("Integer = 7");
	EXPECT_EQ(m_values.integer, 7);
}
#endif
