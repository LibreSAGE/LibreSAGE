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

// The xfer library (Common/Libraries/Source/xfer) and the functions for the types of the game on
// top of it (xferhelp.h). The bytes are those of the savegames, and the checksums are compared
// between the players of a network game: neither may change.

#include <gtest/gtest.h>

#include <stdio.h>

#include <list>
#include <string>
#include <vector>

#include "PreRTS.h"

#include "Common/KindOf.h"
#include "Common/Snapshot.h"
#include "Common/XferCRC.h"
#include "Common/XferDeepCRC.h"
#include "Common/XferLoad.h"
#include "Common/XferSave.h"
#include "Common/xferhelp.h"
#include "WWMath/matrix3d.h"

namespace
{

const char *const TEST_FILE = "xfer_test.tmp";

// Writes to and reads from memory, with nothing but the library.
class MemoryXfer : public Xfer
{
public:
	MemoryXfer(XferMode mode, const std::string& bytes = "") : m_bytes(bytes), m_position(0) { m_xferMode = mode; }

	virtual void open(AsciiString identifier) { Xfer::open(identifier); }
	virtual void close() {}
	virtual Int beginBlock() { return 0; }
	virtual void endBlock() {}
	virtual void skip(Int dataSize) { m_position += dataSize; }
	virtual void xferSnapshot(Snapshot *) {}

	const std::string& bytes() const { return m_bytes; }
	bool atEnd() const { return m_position == m_bytes.size(); }

protected:
	virtual void xferImplementation(void *data, Int dataSize)
	{
		if (m_xferMode == XFER_LOAD) {
			ASSERT_LE(m_position + dataSize, m_bytes.size());
			memcpy(data, m_bytes.data() + m_position, dataSize);
			m_position += dataSize;
		} else {
			m_bytes.append((const char *)data, dataSize);
		}
	}

private:
	std::string m_bytes;
	size_t m_position;
};

template <size_t N> std::string bytes(const char (&text)[N]) { return std::string(text, N - 1); }

std::string readFile(const char *name)
{
	std::string content;
	FILE *file = fopen(name, "rb");
	EXPECT_TRUE(file != NULL) << name;
	if (file != NULL) {
		for (int c = fgetc(file); c != EOF; c = fgetc(file))
			content += (char)c;
		fclose(file);
	}
	return content;
}

UnsignedInt crcOf(const std::string& data)
{
	std::string copy = data;
	XferCRC crc;
	crc.open("test");
	crc.xferUser(&copy[0], (Int)copy.size());
	crc.close();
	return crc.getCRC();
}

class CrcSnapshot : public Snapshot
{
public:
	CrcSnapshot() : crcs(0), xfers(0) {}
	int crcs;
	int xfers;

protected:
	virtual void crc(Xfer *) { ++crcs; }
	virtual void xfer(Xfer *) { ++xfers; }
	virtual void loadPostProcess() {}
};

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

TEST(XferCRC, CallsTheCrcOfASnapshot)
{
	CrcSnapshot snapshot;
	XferCRC crc;
	crc.open("test");
	crc.xferSnapshot(&snapshot);
	crc.xferSnapshot(NULL);
	EXPECT_EQ(snapshot.crcs, 1);
	EXPECT_EQ(snapshot.xfers, 0);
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

// Savegames have the names of these types, as their numbers differ between versions.
TEST(XferHelp, SavesKindOfByName)
{
	KindOfType kind = KINDOF_SELECTABLE;
	XferSave save;
	save.open(TEST_FILE);
	xferKindOf(&save, &kind);
	save.close();
	EXPECT_EQ(readFile(TEST_FILE), bytes("\x01\x0a") + "SELECTABLE");

	kind = KINDOF_OBSTACLE;
	XferLoad load;
	load.open(TEST_FILE);
	xferKindOf(&load, &kind);
	load.close();
	EXPECT_EQ(kind, KINDOF_SELECTABLE);
	remove(TEST_FILE);
}

// The checksums have the numbers instead.
TEST(XferHelp, ChecksumsHaveTheNumbers)
{
	KindOfType kind = KINDOF_SELECTABLE;
	MemoryXfer kindOf(XFER_CRC);
	xferKindOf(&kindOf, &kind);
	EXPECT_EQ(kindOf.bytes(), bytes("\x01\x01\x00\x00\x00"));

	ScienceVec sciences;
	sciences.push_back((ScienceType)0x0102);
	sciences.push_back((ScienceType)3);
	MemoryXfer science(XFER_CRC);
	xferScienceVec(&science, &sciences);
	EXPECT_EQ(science.bytes(), bytes("\x01\x02\x00\x02\x01\x00\x00\x03\x00\x00\x00"));

	UpgradeMaskType upgrades;
	upgrades.set(0);
	upgrades.set(9);
	MemoryXfer upgrade(XFER_CRC);
	xferUpgradeMask(&upgrade, &upgrades);
	ASSERT_EQ(upgrade.bytes().size(), 1 + sizeof(UpgradeMaskType));
	EXPECT_EQ(upgrade.bytes().substr(0, 5), bytes("\x01\x01\x02\x00\x00"));

	AsciiString map = "maps\\test\\test.map";
	MemoryXfer mapName(XFER_CRC);
	xferMapName(&mapName, &map);
	EXPECT_EQ(mapName.bytes(), "");
}
