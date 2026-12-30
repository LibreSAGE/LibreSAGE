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

// The list of the subsystems (Common/Libraries/Source/subsystem). They depend on each other: the
// order in which the list starts, resets and deletes them must not change. The files they load can
// come from a legend, as in The Battle for Middle-earth.

#include <gtest/gtest.h>

#include <string.h>

#include <map>
#include <string>
#include <vector>

#include "Lib/BaseType.h"
#include "Common/Debug.h"
#include "Common/Errors.h"
#include <file/ArchiveFileSystem.h>
#include <file/FileSystem.h>
#include <file/LocalFileSystem.h>
#include <file/RAMFile.h>
#include <ini/INI.h>
#include <subsystem/SubsystemInterface.h>
#include <subsystem/SubsystemLegend.h>
#include <xfer/XferCRC.h>

namespace
{

typedef std::vector<std::string> Calls;

class TestSubsystem : public SubsystemInterface
{
public:
	TestSubsystem(Calls *calls) : m_calls(calls) {}
	virtual ~TestSubsystem() { add("delete"); }

	virtual void init() { add("init"); }
	virtual void postProcessLoad() { add("postProcessLoad"); }
	virtual void reset() { add("reset"); }
	virtual void update() { add("update"); }

private:
	void add(const char *call) { m_calls->push_back(std::string(call) + " " + m_name.str()); }

	Calls *m_calls;
};

Calls calls(const char *first, const char *second)
{
	Calls result;
	result.push_back(first);
	result.push_back(second);
	return result;
}

// A file of TestLocalFileSystem.
class TestFile : public RAMFile
{
	MEMORY_POOL_GLUE_WITH_USERLOOKUP_CREATE(TestFile, "TestFile")
public:
	TestFile() {}

	Bool openContent(const char *filename, const std::string &content)
	{
		if (!File::open(filename, File::READ))
			return FALSE;
		m_size = (Int)content.size();
		m_data = MSGNEW("TestFile") Char[content.size() + 1];
		memcpy(m_data, content.data(), content.size());
		m_pos = 0;
		deleteOnClose();
		return TRUE;
	}
};

TestFile::~TestFile() {}

// The files are in memory, with the names as the engine writes them.
class TestLocalFileSystem : public LocalFileSystem
{
public:
	std::map<std::string, std::string> files;

	virtual void init() {}
	virtual void reset() {}
	virtual void update() {}

	virtual File *openFile(const Char *filename, Int)
	{
		std::map<std::string, std::string>::const_iterator it = files.find(filename);
		if (it == files.end())
			return NULL;
		TestFile *file = newInstance(TestFile);
		return file->openContent(filename, it->second) ? file : NULL;
	}
	virtual Bool doesFileExist(const Char *filename) const { return files.count(filename) != 0; }
	virtual void getFileListInDirectory(const AsciiString &, const AsciiString &directory, const AsciiString &,
		FilenameList &filenameList, Bool) const
	{
		for (std::map<std::string, std::string>::const_iterator it = files.begin(); it != files.end(); ++it)
			if (it->first.compare(0, directory.getLength(), directory.str()) == 0)
				filenameList.insert(it->first.c_str());
	}
	virtual Bool getFileInfo(const AsciiString &, FileInfo *) const { return FALSE; }
	virtual Bool createDirectory(AsciiString) { return FALSE; }
};

// No archives.
class TestArchiveFileSystem : public ArchiveFileSystem
{
public:
	virtual void init() {}
	virtual void update() {}
	virtual void reset() {}
	virtual void postProcessLoad() {}
	virtual ArchiveFile *openArchiveFile(const Char *) { return NULL; }
	virtual void closeArchiveFile(const Char *) {}
	virtual void closeAllArchiveFiles() {}
	virtual void closeAllFiles() {}
	virtual Bool loadBigFilesFromDirectory(AsciiString, AsciiString, Bool) { return FALSE; }
};

// Collects the lines as they go into the checksum.
class LineXfer : public XferCRC
{
public:
	std::vector<std::string> lines;

protected:
	virtual void xferImplementation(void *data, Int dataSize) { lines.push_back(std::string((const char *)data, dataSize)); }
};

const char *const LEGEND_FILE = "SubsystemLegend.ini";

std::vector<std::string> theLoadedFiles;

void parseTestFile(INI *ini)
{
	theLoadedFiles.push_back(ini->getFilename().str());
}

BlockParse theTestBlocks[] =
{
	{ NULL, "SubsystemTestFile", parseTestFile },
	{ NULL, NULL, NULL }
};

struct TestBlocks
{
	TestBlocks() { registerBlockParses(theTestBlocks); }
} theTestBlocksRegistration;

class SubsystemLegendTest : public ::testing::Test
{
protected:
	virtual void SetUp()
	{
		TheFileSystem = new FileSystem;
		m_files = new TestLocalFileSystem;
		TheLocalFileSystem = m_files;
		TheArchiveFileSystem = new TestArchiveFileSystem;
		TheSubsystemList = new SubsystemInterfaceList;
		TheSubsystemLegend = new SubsystemLegend;
		TheSubsystemLegend->init();
		theLoadedFiles.clear();
	}
	virtual void TearDown()
	{
		TheSubsystemList->shutdownAll();
		delete TheSubsystemLegend;
		TheSubsystemLegend = NULL;
		delete TheSubsystemList;
		TheSubsystemList = NULL;
		delete TheArchiveFileSystem;
		TheArchiveFileSystem = NULL;
		delete TheLocalFileSystem;
		TheLocalFileSystem = NULL;
		delete TheFileSystem;
		TheFileSystem = NULL;
	}

	void loadLegend(const char *text)
	{
		m_files->files[LEGEND_FILE] = text;
		INI ini;
		ini.load(LEGEND_FILE, INI_LOAD_OVERWRITE, NULL);
	}
	void addFile(const char *name) { m_files->files[name] = std::string("SubsystemTestFile ") + name + "\n"; }
	void initSubsystem(const char *name, const char *path)
	{
		TheSubsystemList->initSubsystem(new TestSubsystem(&m_calls), path, NULL, NULL, NULL, name);
	}

	TestLocalFileSystem *m_files;
	Calls m_calls;
};

} // namespace

TEST(SubsystemInterfaceList, KeepsTheOrderOfTheSubsystems)
{
	Calls log;
	SubsystemInterfaceList list;
	list.initSubsystem(new TestSubsystem(&log), NULL, NULL, NULL, NULL, "A");
	list.initSubsystem(new TestSubsystem(&log), NULL, NULL, NULL, NULL, "B");
	EXPECT_EQ(log, calls("init A", "init B"));	// with their names already

	log.clear();
	list.postProcessLoadAll();
	EXPECT_EQ(log, calls("postProcessLoad A", "postProcessLoad B"));

	log.clear();
	list.resetAll();
	EXPECT_EQ(log, calls("reset B", "reset A"));

	log.clear();
	list.shutdownAll();
	EXPECT_EQ(log, calls("delete B", "delete A"));

	log.clear();
	list.shutdownAll();
	list.resetAll();
	EXPECT_TRUE(log.empty());
}

TEST(SubsystemInterface, UpdatesThroughItsWrapper)
{
	Calls log;
	{
		TestSubsystem subsystem(&log);
		subsystem.setName("A");
		subsystem.UPDATE();
		EXPECT_STREQ(subsystem.getName().str(), "A");
	}
	EXPECT_EQ(log, calls("update A", "delete A"));
}

TEST_F(SubsystemLegendTest, ReadsTheBlocks)
{
	loadLegend(
		"LoadSubsystem TheWeapons\n"
		"  Loader = INI\n"
		"  InitFile = Default\\Weapon.ini\n"
		"  InitFile = Weapon.ini\n"
		"  InitPath = Weapons\n"
		"  Extension = wpn\n"
		"  InitFileDebug = WeaponDebug.ini\n"
		"  ExcludePathDebug = Weapons\\Old\n"
		"End\n"
		"LoadSubsystem TheTexts\n"
		"  Loader = STR\n"
		"End\n");

	const SubsystemDirective *weapons = TheSubsystemLegend->getSubsystemDirective("TheWeapons");
	ASSERT_TRUE(weapons != NULL);
	EXPECT_EQ(weapons->m_loader, SUBSYSTEM_LOADER_INI);
	ASSERT_EQ(weapons->m_initFiles.size(), 2u);
	EXPECT_STREQ(weapons->m_initFiles[0].str(), "Default\\Weapon.ini");
	EXPECT_STREQ(weapons->m_initFiles[1].str(), "Weapon.ini");
	ASSERT_EQ(weapons->m_initPaths.size(), 1u);
	EXPECT_STREQ(weapons->m_initPaths[0].str(), "Weapons");
	ASSERT_EQ(weapons->m_extensions.size(), 1u);
	EXPECT_STREQ(weapons->m_extensions[0].str(), "wpn");
	ASSERT_EQ(weapons->m_debugInitFiles.size(), 1u);
	EXPECT_STREQ(weapons->m_debugInitFiles[0].str(), "WeaponDebug.ini");
	ASSERT_EQ(weapons->m_debugExcludePaths.size(), 1u);
	EXPECT_STREQ(weapons->m_debugExcludePaths[0].str(), "Weapons\\Old");
	EXPECT_TRUE(TheSubsystemLegend->hasExcludedPaths());

	const SubsystemDirective *texts = TheSubsystemLegend->getSubsystemDirective("TheTexts");
	ASSERT_TRUE(texts != NULL);
	EXPECT_EQ(texts->m_loader, SUBSYSTEM_LOADER_STR);
	EXPECT_TRUE(texts->m_initFiles.empty());

	EXPECT_TRUE(TheSubsystemLegend->getSubsystemDirective("theweapons") == NULL);

	TheSubsystemLegend->reset();
	EXPECT_TRUE(TheSubsystemLegend->getSubsystemDirective("TheWeapons") == NULL);
	EXPECT_FALSE(TheSubsystemLegend->hasExcludedPaths());
}

TEST_F(SubsystemLegendTest, ReplacesTheFilesInTheCode)
{
	addFile("Code.ini");
	addFile("First.ini");
	addFile("Second.ini");
	addFile("Debug.ini");
	loadLegend(
		"LoadSubsystem TheWeapons\n"
		"  InitFileDebug = Debug.ini\n"
		"  InitFile = Second.ini\n"
		"  InitFile = First.ini\n"
		"End\n"
		"LoadSubsystem TheEmptyBlock\n"
		"End\n");

	LineXfer xfer;
	xfer.open("test");
	TheSubsystemList->setXfer(&xfer);

	Calls expected = calls("Second.ini", "First.ini");	// in the order of the legend
#if defined(_DEBUG) || defined(_INTERNAL)
	expected.push_back("Debug.ini");
#endif
	initSubsystem("TheWeapons", "Code.ini");
	EXPECT_EQ(theLoadedFiles, expected);
	// The checksum has both files of the legend, but not the one for Debug builds.
	std::string checked;
	for (size_t i = 0; i < xfer.lines.size(); ++i)
		checked += xfer.lines[i].c_str();
	EXPECT_EQ(checked, "SubsystemTestFile Second.iniSubsystemTestFile First.ini");
	xfer.close();

	theLoadedFiles.clear();
	initSubsystem("TheEmptyBlock", "Code.ini");
	initSubsystem("TheUnknown", "Code.ini");
	EXPECT_EQ(theLoadedFiles, calls("Code.ini", "Code.ini"));

	TheSubsystemList->shutdownAll();
	EXPECT_TRUE(TheSubsystemList->getXfer() == NULL);
}

TEST_F(SubsystemLegendTest, LoadsFolders)
{
	addFile("Object\\Air\\Jet.ini");
	addFile("Object\\Old\\Tank.ini");
	addFile("Object\\OldAir\\Zeppelin.ini");
	addFile("Object\\Zone.ini");
	addFile("Objects.ini");
	loadLegend(
		"LoadSubsystem TheObjects\n"
		"  InitPath = Object\n"
		"  ExcludePathDebug = Object\\Old\n"
		"End\n");

	Calls expected = calls("Object\\Zone.ini", "Object\\Air\\Jet.ini");	// the subfolders last
#if !defined(_DEBUG) && !defined(_INTERNAL)
	expected.push_back("Object\\Old\\Tank.ini");
#endif
	expected.push_back("Object\\OldAir\\Zeppelin.ini");
	initSubsystem("TheObjects", NULL);
	EXPECT_EQ(theLoadedFiles, expected);
}

// These stop a Debug build.
#ifndef DEBUG_CRASHING
TEST_F(SubsystemLegendTest, UsesTheFirstOfTwoBlocks)
{
	loadLegend(
		"LoadSubsystem TheWeapons\n"
		"  InitFile = First.ini\n"
		"End\n"
		"LoadSubsystem TheWeapons\n"
		"  InitFile = Second.ini\n"
		"End\n");
	const SubsystemDirective *weapons = TheSubsystemLegend->getSubsystemDirective("TheWeapons");
	ASSERT_TRUE(weapons != NULL);
	ASSERT_EQ(weapons->m_initFiles.size(), 1u);
	EXPECT_STREQ(weapons->m_initFiles[0].str(), "First.ini");
}

TEST_F(SubsystemLegendTest, RejectsAnUnknownLoader)
{
	EXPECT_ANY_THROW(loadLegend("LoadSubsystem TheWeapons\n  Loader = XML\nEnd\n"));
}

TEST_F(SubsystemLegendTest, RejectsTheBlockWithoutALegend)
{
	delete TheSubsystemLegend;
	TheSubsystemLegend = NULL;
	EXPECT_ANY_THROW(loadLegend("LoadSubsystem TheWeapons\nEnd\n"));
}
#endif
