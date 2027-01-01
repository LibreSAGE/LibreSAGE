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

// The file library (Common/Libraries/Source/file): files on the disk, in memory and in BIG
// archives, and how FileSystem looks for them.

#include <gtest/gtest.h>

#include <SDL3/SDL_filesystem.h>
#include <SDL3/SDL_iostream.h>

#include <string>

#include "PreRTS.h"

#include <file/ArchiveFileSystem.h>
#include "Common/File.h"
#include "Common/FileSystem.h"
#include "Common/LocalFileSystem.h"
#include "Common/NameKeyGenerator.h"
#include <file/RAMFile.h>
#include <file/SDL3BIGFileSystem.h>
#include <file/SDL3LocalFileSystem.h>

namespace
{

const char *const TEST_FILE = "file_test.txt";
const char *const TEST_ARCHIVE = "file_test.big";

void addBigEndian(std::string &data, unsigned int value)
{
	for (int shift = 24; shift >= 0; shift -= 8)
		data += (char)((value >> shift) & 0xff);
}

// A BIG archive with one file.
std::string makeArchive(const std::string &name, const std::string &content, const char *identifier = "BIGF")
{
	const unsigned int offset = 16 + 8 + (unsigned int)name.size() + 1;
	const unsigned int size = offset + (unsigned int)content.size();
	std::string data = identifier;
	for (int shift = 0; shift < 32; shift += 8)
		data += (char)((size >> shift) & 0xff);
	addBigEndian(data, 1);
	addBigEndian(data, offset);
	addBigEndian(data, offset);
	addBigEndian(data, (unsigned int)content.size());
	data += name;
	data += '\0';
	return data + content;
}

class FileTest : public ::testing::Test
{
protected:
	virtual void SetUp()
	{
		TheFileSystem = new FileSystem;
		TheLocalFileSystem = new SDL3LocalFileSystem;
		TheArchiveFileSystem = new SDL3BIGFileSystem;
		TheNameKeyGenerator = new NameKeyGenerator;
		TheNameKeyGenerator->init();
	}
	virtual void TearDown()
	{
		delete TheNameKeyGenerator;
		TheNameKeyGenerator = NULL;
		delete TheArchiveFileSystem;
		TheArchiveFileSystem = NULL;
		delete TheLocalFileSystem;
		TheLocalFileSystem = NULL;
		delete TheFileSystem;
		TheFileSystem = NULL;
		SDL_RemovePath(TEST_FILE);
		SDL_RemovePath(TEST_ARCHIVE);
	}

	static void save(const char *name, const std::string &content)
	{
		ASSERT_TRUE(SDL_SaveFile(name, content.data(), content.size()));
	}
	static void loadArchive(const std::string &name, const std::string &content)
	{
		save(TEST_ARCHIVE, makeArchive(name, content));
		ASSERT_TRUE(TheArchiveFileSystem->loadBigFilesFromDirectory("", TEST_ARCHIVE));
	}
	static std::string readAll(File *file)
	{
		std::string content(file->size(), '\0');
		if (!content.empty())
			EXPECT_EQ(file->read(&content[0], (Int)content.size()), (Int)content.size());
		return content;
	}
};

} // namespace

TEST_F(FileTest, WritesAndReadsAFile)
{
	File *file = TheFileSystem->openFile(TEST_FILE, File::WRITE | File::CREATE | File::TEXT);
	ASSERT_TRUE(file != NULL);
	EXPECT_TRUE(file->print("%s=%d", "tanks", 12));
	file->close();

	file = TheFileSystem->openFile(TEST_FILE, File::READ | File::BINARY);
	ASSERT_TRUE(file != NULL);
	EXPECT_EQ(file->size(), 8);
	EXPECT_EQ(readAll(file), "tanks=12");
	EXPECT_TRUE(file->eof());
	EXPECT_EQ(file->seek(-2, File::END), 6);
	char digits[2];
	EXPECT_EQ(file->read(digits, 2), 2);
	EXPECT_EQ(std::string(digits, 2), "12");
	file->close();
}

TEST_F(FileTest, OpensNoMissingFile)
{
	EXPECT_TRUE(TheFileSystem->openFile("file_test_missing.txt", File::READ) == NULL);
}

TEST_F(FileTest, ScansAFileInMemory)
{
	save(TEST_FILE, "count -12 speed 2.5 name\nsecond line\nlast");
	RAMFile *file = newInstance(RAMFile);
	ASSERT_TRUE(file->open(TEST_FILE, File::READ | File::BINARY));

	Int count;
	Real speed;
	AsciiString name;
	char line[32];
	EXPECT_TRUE(file->scanInt(count));
	EXPECT_EQ(count, -12);
	EXPECT_TRUE(file->scanReal(speed));
	EXPECT_EQ(speed, 2.5f);
	EXPECT_TRUE(file->scanString(name));
	EXPECT_STREQ(name.str(), "name");
	file->nextLine();
	file->nextLine(line, sizeof(line));
	EXPECT_STREQ(line, "second line\n");
	EXPECT_TRUE(file->scanString(name));
	EXPECT_STREQ(name.str(), "last");
	EXPECT_FALSE(file->scanString(name));
	EXPECT_FALSE(file->scanInt(count));

	file->close();
	file->deleteInstance();
}

TEST_F(FileTest, KeepsThePositionInsideAFileInMemory)
{
	save(TEST_FILE, "0123456789");
	RAMFile *file = newInstance(RAMFile);
	ASSERT_TRUE(file->open(TEST_FILE, File::READ | File::BINARY));

	EXPECT_EQ(file->seek(-5, File::START), 0);
	EXPECT_EQ(file->seek(50, File::START), 10);
	EXPECT_EQ(file->seek(-3, File::CURRENT), 7);
	char data[8];
	EXPECT_EQ(file->read(data, sizeof(data)), 3);
	EXPECT_EQ(std::string(data, 3), "789");
	EXPECT_EQ(file->write(data, 1), -1);

	file->close();
	EXPECT_EQ(file->read(data, 1), -1);
	file->deleteInstance();
}

TEST_F(FileTest, ReadsFromAnArchive)
{
	loadArchive("Data\\INI\\FileTest.ini", "Weapon Gun");

	// Neither the case nor the kind of slash matters.
	EXPECT_TRUE(TheFileSystem->doesFileExist("Data\\INI\\FileTest.ini"));
	EXPECT_TRUE(TheFileSystem->doesFileExist("data/ini/filetest.INI"));
	EXPECT_FALSE(TheFileSystem->doesFileExist("Data\\INI\\Other.ini"));
	EXPECT_FALSE(TheFileSystem->doesFileExist("Data\\Other\\FileTest.ini"));

	const Int access[] = { File::READ | File::BINARY, File::READ | File::BINARY | File::STREAMING };
	for (int i = 0; i < 2; ++i)
	{
		File *file = TheFileSystem->openFile("Data\\INI\\FileTest.ini", access[i]);
		ASSERT_TRUE(file != NULL);
		EXPECT_EQ(readAll(file), "Weapon Gun");
		file->close();
	}

	FileInfo info;
	ASSERT_TRUE(TheFileSystem->getFileInfo("Data\\INI\\FileTest.ini", &info));
	EXPECT_EQ(info.sizeLow, 10);

	FilenameList files;
	TheArchiveFileSystem->getFileListInDirectory("", "Data\\INI\\", "*.ini", files, FALSE);
	ASSERT_EQ(files.size(), 1u);
	EXPECT_EQ(files.begin()->compareNoCase("Data\\INI\\FileTest.ini"), 0);
}

// Most archives of The Battle for Middle-earth
TEST_F(FileTest, ReadsFromABig4Archive)
{
	save(TEST_ARCHIVE, makeArchive("data\\ini\\test.ini", "content", "BIG4"));
	ASSERT_TRUE(TheArchiveFileSystem->loadBigFilesFromDirectory("", TEST_ARCHIVE));
	File *file = TheFileSystem->openFile("Data\\INI\\test.ini", File::READ | File::BINARY);
	ASSERT_TRUE(file != NULL);
	EXPECT_EQ(readAll(file), "content");
	file->close();
}

TEST_F(FileTest, PrefersTheFileOnTheDisk)
{
	loadArchive(TEST_FILE, "archive");
	File *file = TheFileSystem->openFile(TEST_FILE, File::READ | File::BINARY);
	ASSERT_TRUE(file != NULL);
	EXPECT_EQ(readAll(file), "archive");
	file->close();

	save(TEST_FILE, "disk");
	file = TheFileSystem->openFile(TEST_FILE, File::READ | File::BINARY);
	ASSERT_TRUE(file != NULL);
	EXPECT_EQ(readAll(file), "disk");
	file->close();
}

TEST_F(FileTest, RemembersWhichFilesExistUntilOneIsWritten)
{
	EXPECT_FALSE(TheFileSystem->doesFileExist(TEST_FILE));
	save(TEST_FILE, "new");
	EXPECT_FALSE(TheFileSystem->doesFileExist(TEST_FILE));

	File *file = TheFileSystem->openFile(TEST_FILE, File::WRITE | File::CREATE | File::BINARY);
	ASSERT_TRUE(file != NULL);
	file->close();
	EXPECT_TRUE(TheFileSystem->doesFileExist(TEST_FILE));
}

// The numbers of the name keys reach the game logic, so a replay needs those of the retail game:
// Zero Hour makes a key for each file that it looks for, and Generals makes none.
TEST_F(FileTest, MakesTheNameKeysOfTheRetailGame)
{
	const Int first = (Int)TheNameKeyGenerator->nameToKey("FileTestFirst");
	TheFileSystem->doesFileExist("File_Test_Missing.txt");
	TheFileSystem->doesFileExist("file_test_missing.TXT");
	const Int second = (Int)TheNameKeyGenerator->nameToKey("FileTestSecond");
#ifdef RTS_GAME_GENERALS
	EXPECT_EQ(second - first, 1);
#else
	EXPECT_EQ(second - first, 2);
	EXPECT_EQ((Int)TheNameKeyGenerator->nameToLowercaseKey("file_test_missing.txt"), first + 1);
#endif
}
