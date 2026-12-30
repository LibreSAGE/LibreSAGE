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

// The xfer library (Common/Libraries/Source/xfer). The bytes are those of the savegames, and the
// checksums are compared between the players of a network game: neither may change. The functions
// for the types of the game are in xferhelp_test.cpp.

#include <gtest/gtest.h>

#include <stdio.h>

#include <list>
#include <string>
#include <vector>

#include "Common/XferCRC.h"
#include <xfer/XferDeepCRC.h>
#include <xfer/XferLoad.h>
#include <xfer/XferSave.h>
#include "WWMath/matrix3d.h"
#include "xfer_test.h"

namespace
{

const char *const TEST_FILE = "xfer_test.tmp";

UnsignedInt crcOf(const std::string& data)
{
	std::string copy = data;
	XferCRC crc;
	crc.open("test");
	crc.xferUser(&copy[0], (Int)copy.size());
	crc.close();
	return crc.getCRC();
}

} // namespace

TEST(Xfer, WritesPlainValuesAsTheyAre)
{
	Byte byte = -2;
	UnsignedByte unsignedByte = 0xfe;
	Bool yes = TRUE;
	Short number = -2;
	UnsignedShort unsignedShort = 0x1234;
	Int integer = -2;
	UnsignedInt unsignedInt = 0x12345678;
	Int64 large = ((Int64)0x01020304 << 32) | 0x05060708;
	Real real = 1.5f;
	ObjectID object = (ObjectID)7;
	DrawableID drawable = (DrawableID)8;

	MemoryXfer save(XFER_SAVE);
	save.xferByte(&byte);
	save.xferUnsignedByte(&unsignedByte);
	save.xferBool(&yes);
	save.xferShort(&number);
	save.xferUnsignedShort(&unsignedShort);
	save.xferInt(&integer);
	save.xferUnsignedInt(&unsignedInt);
	save.xferInt64(&large);
	save.xferReal(&real);
	save.xferObjectID(&object);
	save.xferDrawableID(&drawable);
	save.xferMarkerLabel("not written");

	EXPECT_EQ(save.bytes(), bytes("\xfe\xfe\x01\xfe\xff\x34\x12\xfe\xff\xff\xff\x78\x56\x34\x12"
		"\x08\x07\x06\x05\x04\x03\x02\x01\x00\x00\xc0\x3f\x07\x00\x00\x00\x08\x00\x00\x00"));
}

TEST(Xfer, ReadsWhatItWrote)
{
	Coord3D coord = { 1.0f, -2.0f, 3.5f };
	ICoord2D cell = { -4, 5 };
	RealRange range = { 0.25f, 0.75f };
	RGBColor color = { 0.1f, 0.2f, 0.3f };
	Matrix3D matrix(1);
	matrix[1].W = 42.0f;
	std::list<Int> numbers;
	numbers.push_back(3);
	numbers.push_back(-1);
	std::vector<ObjectID> objects(2, (ObjectID)9);

	MemoryXfer save(XFER_SAVE);
	save.xferCoord3D(&coord);
	save.xferICoord2D(&cell);
	save.xferRealRange(&range);
	save.xferRGBColor(&color);
	save.xferMatrix3D(&matrix);
	save.xferSTLIntList(&numbers);
	save.xferSTLObjectIDVector(&objects);

	Coord3D coord2 = { 0.0f, 0.0f, 0.0f };
	ICoord2D cell2 = { 0, 0 };
	RealRange range2 = { 0.0f, 0.0f };
	RGBColor color2 = { 0.0f, 0.0f, 0.0f };
	Matrix3D matrix2(1);
	std::list<Int> numbers2;
	std::vector<ObjectID> objects2;

	MemoryXfer load(XFER_LOAD, save.bytes());
	load.xferCoord3D(&coord2);
	load.xferICoord2D(&cell2);
	load.xferRealRange(&range2);
	load.xferRGBColor(&color2);
	load.xferMatrix3D(&matrix2);
	load.xferSTLIntList(&numbers2);
	load.xferSTLObjectIDVector(&objects2);

	EXPECT_TRUE(load.atEnd());
	EXPECT_EQ(coord2.x, coord.x);
	EXPECT_EQ(coord2.y, coord.y);
	EXPECT_EQ(coord2.z, coord.z);
	EXPECT_EQ(cell2.x, cell.x);
	EXPECT_EQ(cell2.y, cell.y);
	EXPECT_EQ(range2.lo, range.lo);
	EXPECT_EQ(range2.hi, range.hi);
	EXPECT_EQ(color2.green, color.green);
	EXPECT_EQ(matrix2[1].W, 42.0f);
	EXPECT_EQ(matrix2[0].X, 1.0f);
	EXPECT_TRUE(numbers2 == numbers);
	EXPECT_TRUE(objects2 == objects);
}

// A list has a version and the number of its entries in front.
TEST(Xfer, WritesListsWithTheirSize)
{
	std::list<Int> numbers(1, 5);
	MemoryXfer save(XFER_SAVE);
	save.xferSTLIntList(&numbers);
	EXPECT_EQ(save.bytes(), bytes("\x01\x01\x00\x05\x00\x00\x00"));
}

// These stop in the Debug and Internal builds.
#if !defined(_DEBUG) && !defined(_INTERNAL)
TEST(Xfer, RejectsNewerVersions)
{
	MemoryXfer load(XFER_LOAD, "\x03");
	XferVersion version = 0;
	EXPECT_THROW(load.xferVersion(&version, 2), XferStatus);
}

TEST(Xfer, RejectsListsThatAreNotEmpty)
{
	MemoryXfer load(XFER_LOAD, bytes("\x01\x01\x00\x05\x00\x00\x00"));
	std::list<Int> numbers(1, 5);
	EXPECT_THROW(load.xferSTLIntList(&numbers), XferStatus);
}
#endif

// Worked out by hand: each value of 4 bytes is added in network byte order, after the sum so far
// was rotated by a bit. The rest is filled up with zeros at the front.
TEST(XferCRC, KnownValues)
{
	EXPECT_EQ(crcOf(bytes("\x01\x02\x03\x04")), 0x04030201U);
	EXPECT_EQ(crcOf(bytes("\x01\x02\x03\x04\x80\x00\x00\x00")), 0x08060482U);
	EXPECT_EQ(crcOf(bytes("\x01\x02\x03\x04\x80\x00\x00\x00\x00\x00\x00\x00")), 0x110c0804U);
	EXPECT_EQ(crcOf("AB"), 0x41420000U);
}

TEST(XferCRC, StartsAgainWhenOpened)
{
	Int value = 5;
	XferCRC crc;
	EXPECT_EQ(crc.getXferMode(), XFER_CRC);
	crc.open("first");
	crc.xferInt(&value);
	EXPECT_NE(crc.getCRC(), 0U);
	crc.open("second");
	EXPECT_EQ(crc.getCRC(), 0U);
}

// The deep checksum also writes what it adds up to a file.
TEST(XferDeepCRC, WritesAFileWithTheSameChecksum)
{
	Int value = 0x04030201;
	XferDeepCRC crc;
	crc.open(TEST_FILE);
	crc.xferInt(&value);
	crc.close();
	EXPECT_EQ(crc.getCRC(), crcOf(bytes("\x01\x02\x03\x04")));
	EXPECT_EQ(readFile(TEST_FILE), bytes("\x01\x02\x03\x04"));
	remove(TEST_FILE);
}

// A block starts with its size, so that a savegame can be read without knowing each block.
TEST(XferSave, WritesTheSizeOfEachBlock)
{
	Int number = 0x01020304;
	UnsignedByte last = 0xff;
	XferSave save;
	save.open(TEST_FILE);
	save.beginBlock();
	save.xferInt(&number);
	save.beginBlock();
	save.xferUnsignedByte(&last);
	save.endBlock();
	save.endBlock();
	save.close();
	EXPECT_EQ(readFile(TEST_FILE), bytes("\x09\x00\x00\x00\x04\x03\x02\x01\x01\x00\x00\x00\xff"));
	remove(TEST_FILE);
}

TEST(XferLoad, ReadsAndSkipsWhatXferSaveWrote)
{
	AsciiString name = "name";
	UnicodeString title;
	title.translate("title");
	Int number = 7;
	XferSave save;
	save.open(TEST_FILE);
	save.beginBlock();
	save.xferAsciiString(&name);
	save.endBlock();
	save.xferUnicodeString(&title);
	save.xferInt(&number);
	save.close();

	UnicodeString loadedTitle;
	Int loadedNumber = 0;
	XferLoad load;
	load.open(TEST_FILE);
	load.skip(load.beginBlock());
	load.xferUnicodeString(&loadedTitle);
	load.xferInt(&loadedNumber);
#ifndef DEBUG_CRASHING	// which stops there
	EXPECT_THROW(load.xferInt(&loadedNumber), XferStatus);
#endif
	load.close();
	EXPECT_EQ(loadedTitle.compare(title), 0);
	EXPECT_EQ(loadedNumber, 7);
	remove(TEST_FILE);
}
