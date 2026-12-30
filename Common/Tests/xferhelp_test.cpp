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

// The functions of the engine on top of the xfer library: those for the types of the game
// (xferhelp.h), and the snapshots.

#include <gtest/gtest.h>

#include <stdio.h>

#include "PreRTS.h"

#include "Common/KindOf.h"
#include "Common/Snapshot.h"
#include "Common/XferCRC.h"
#include "Common/XferLoad.h"
#include "Common/XferSave.h"
#include "Common/xferhelp.h"
#include "xfer_test.h"

namespace
{

const char *const TEST_FILE = "xferhelp_test.tmp";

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
