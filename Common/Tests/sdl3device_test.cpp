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

// Tests of the SDL3 device (RTS_SDL3): the local and the .big file systems on a folder of
// files the tests make, the animated cursors and the keys. RTS_TEST_CURSORS=<Data/Cursors of
// an install> also loads all cursors of the game.

#include <gtest/gtest.h>

#include <SDL3/SDL_filesystem.h>
#include <SDL3/SDL_iostream.h>
#include <SDL3/SDL_stdinc.h>
#include <SDL3/SDL_surface.h>

#include <iostream>
#include <set>
#include <string>
#include <utility>
#include <vector>

#include "Common/File.h"
#include "Common/GameMemory.h"
#include "GameClient/KeyDefs.h"
#include "GameNetwork/GameSpy/ThreadUtils.h"
#include <file/SDL3BIGFileSystem.h>
#include <file/SDL3LocalFileSystem.h>
#include "SDL3Device/GameClient/SDL3AnimatedCursor.h"
#include "SDL3Device/GameClient/SDL3Keyboard.h"

namespace
{

// The memory manager, which the files and strings of the engine need.
class MemoryManagerEnvironment : public ::testing::Environment
{
public:
	virtual void SetUp() { initMemoryManager(); }
	virtual void TearDown() { shutdownMemoryManager(); }
};
::testing::Environment *const memoryManager = ::testing::AddGlobalTestEnvironment(new MemoryManagerEnvironment);

const char *const TEST_FOLDER = "sdl3device_test";

SDL_EnumerationResult SDLCALL removeEntry(void *userdata, const char *dirname, const char *fname)
{
	std::string path = std::string(dirname) + fname;
	SDL_PathInfo info;
	if (SDL_GetPathInfo(path.c_str(), &info) && info.type == SDL_PATHTYPE_DIRECTORY)
		SDL_EnumerateDirectory(path.c_str(), removeEntry, NULL);
	SDL_RemovePath(path.c_str());
	return SDL_ENUM_CONTINUE;
}

void removeTree(const char *path)
{
	SDL_EnumerateDirectory(path, removeEntry, NULL);
	SDL_RemovePath(path);
}

void writeFile(const std::string& path, const std::string& content)
{
	size_t separator = path.find_last_of('/');
	if (separator != std::string::npos)
		SDL_CreateDirectory(path.substr(0, separator).c_str());
	ASSERT_TRUE(SDL_SaveFile(path.c_str(), content.data(), content.size())) << path;
}

void appendU32LE(std::string& out, Uint32 value)
{
	for (int i = 0; i < 4; ++i)
		out += (char)((value >> (8 * i)) & 0xFF);
}

void appendU32BE(std::string& out, Uint32 value)
{
	for (int i = 3; i >= 0; --i)
		out += (char)((value >> (8 * i)) & 0xFF);
}

void appendU16LE(std::string& out, Uint16 value)
{
	out += (char)(value & 0xFF);
	out += (char)(value >> 8);
}

// A .big file: "BIGF", its size (little endian), the number of files and the size of the
// header (big endian), then per file its offset and size (big endian) and its name.
std::string makeBig(const std::vector<std::pair<std::string, std::string> >& files)
{
	Uint32 headerSize = 16;
	for (size_t i = 0; i < files.size(); ++i)
		headerSize += 8 + (Uint32)files[i].first.size() + 1;

	std::string directory;
	std::string data;
	for (size_t i = 0; i < files.size(); ++i) {
		appendU32BE(directory, headerSize + (Uint32)data.size());
		appendU32BE(directory, (Uint32)files[i].second.size());
		directory += files[i].first;
		directory += '\0';
		data += files[i].second;
	}

	std::string big = "BIGF";
	appendU32LE(big, headerSize + (Uint32)data.size());
	appendU32BE(big, (Uint32)files.size());
	appendU32BE(big, headerSize);
	return big + directory + data;
}

std::string riffChunk(const char *id, const std::string& data)
{
	std::string chunk(id, 4);
	appendU32LE(chunk, (Uint32)data.size());
	chunk += data;
	if (data.size() & 1)
		chunk += '\0';
	return chunk;
}

// A 32x32 cursor of 4 bits per pixel in palette colour colorIndex, with the hot spot (5, 7)
// and the top left pixel transparent.
std::string makeCursor(int colorIndex)
{
	std::string dib;
	appendU32LE(dib, 40);			// biSize
	appendU32LE(dib, 32);			// biWidth
	appendU32LE(dib, 64);			// biHeight: colours and mask
	appendU16LE(dib, 1);			// biPlanes
	appendU16LE(dib, 4);			// biBitCount
	for (int i = 0; i < 6; ++i)
		appendU32LE(dib, 0);		// biCompression .. biClrImportant
	// the palette: 0 black, 1 red, 2 green
	for (int i = 0; i < 16; ++i)
		appendU32LE(dib, i == 1 ? 0x00FF0000 : i == 2 ? 0x0000FF00 : 0);
	// the colours, bottom up
	for (int i = 0; i < 32 * 16; ++i)
		dib += (char)((colorIndex << 4) | colorIndex);
	// the mask, bottom up: the last row is the top one
	for (int y = 0; y < 32; ++y) {
		dib += (char)(y == 31 ? 0x80 : 0x00);
		dib += std::string(3, '\0');
	}

	std::string cur;
	appendU16LE(cur, 0);			// reserved
	appendU16LE(cur, 2);			// type: cursor
	appendU16LE(cur, 1);			// images
	cur += (char)32;					// width
	cur += (char)32;					// height
	cur += (char)0;
	cur += (char)0;
	appendU16LE(cur, 5);			// hot spot x
	appendU16LE(cur, 7);			// hot spot y
	appendU32LE(cur, (Uint32)dib.size());
	appendU32LE(cur, 6 + 16);
	return cur + dib;
}

// Two frames (red, green) in three steps (green, red, green) of 6, 12 and 6 jiffies, after an
// INFO list of odd size, as some cursors of the game have.
std::string makeAnimatedCursor()
{
	std::string anih;
	appendU32LE(anih, 36);
	appendU32LE(anih, 2);			// frames
	appendU32LE(anih, 3);			// steps
	for (int i = 0; i < 4; ++i)
		appendU32LE(anih, 0);		// width, height, bits, planes
	appendU32LE(anih, 10);		// display rate
	appendU32LE(anih, 3);			// flags: icons, sequence

	std::string rate, seq;
	appendU32LE(rate, 6);
	appendU32LE(rate, 12);
	appendU32LE(rate, 6);
	appendU32LE(seq, 1);
	appendU32LE(seq, 0);
	appendU32LE(seq, 1);

	std::string body = "ACON";
	body += riffChunk("LIST", "INFO" + riffChunk("INAM", std::string("abcd\0", 5)));
	body += riffChunk("anih", anih);
	body += riffChunk("rate", rate);
	body += riffChunk("seq ", seq);
	body += riffChunk("LIST", "fram" + riffChunk("icon", makeCursor(1)) + riffChunk("icon", makeCursor(2)));
	return riffChunk("RIFF", body);
}

Uint32 pixelAt(SDL_Surface *surface, int x, int y)
{
	return ((const Uint32 *)((const Uint8 *)surface->pixels + y * surface->pitch))[x];
}

// A folder of files with mixed case for each test.
class SDL3FileSystemTest : public ::testing::Test
{
protected:
	virtual void SetUp()
	{
		removeTree(TEST_FOLDER);
		writeFile(std::string(TEST_FOLDER) + "/Data/INI/Foo.ini", "foo");
		writeFile(std::string(TEST_FOLDER) + "/Data/INI/Object/Bar.INI", "bar");
		writeFile(std::string(TEST_FOLDER) + "/Data/Readme.txt", "readme");

		std::vector<std::pair<std::string, std::string> > files;
		files.push_back(std::make_pair(std::string("Data\\INI\\Archived.ini"), std::string("hello")));
		files.push_back(std::make_pair(std::string("data\\Other.txt"), std::string("world!")));
		writeFile(std::string(TEST_FOLDER) + "/Test.BIG", makeBig(files));

		TheLocalFileSystem = &m_localFileSystem;
	}

	virtual void TearDown()
	{
		TheLocalFileSystem = NULL;
		removeTree(TEST_FOLDER);
	}

	static std::set<std::string> names(const FilenameList& list)
	{
		std::set<std::string> result;
		for (FilenameList::const_iterator it = list.begin(); it != list.end(); ++it)
			result.insert(it->str());
		return result;
	}

	SDL3LocalFileSystem m_localFileSystem;
};

}  // namespace

TEST(SDL3LocalFileSystemWildcard, MatchesAsFindFirstFile)
{
	EXPECT_TRUE(SDL3LocalFileSystem::matchesWildcard("Foo.ini", "*.ini"));
	EXPECT_TRUE(SDL3LocalFileSystem::matchesWildcard("Foo.INI", "*.ini"));
	EXPECT_FALSE(SDL3LocalFileSystem::matchesWildcard("Foo.ini.bak", "*.ini"));
	EXPECT_TRUE(SDL3LocalFileSystem::matchesWildcard("Foo", "*.*"));
	EXPECT_TRUE(SDL3LocalFileSystem::matchesWildcard("Foo", "*"));
	EXPECT_TRUE(SDL3LocalFileSystem::matchesWildcard("Map01.map", "Map??.map"));
	EXPECT_FALSE(SDL3LocalFileSystem::matchesWildcard("Map1.map", "Map??.map"));
	EXPECT_TRUE(SDL3LocalFileSystem::matchesWildcard("a.b.c", "*.c"));
	EXPECT_TRUE(SDL3LocalFileSystem::matchesWildcard("SCCScroll0.ani", "*scroll*.ANI"));
	EXPECT_FALSE(SDL3LocalFileSystem::matchesWildcard("", "?"));
}

TEST_F(SDL3FileSystemTest, ListsFilesAsWin32)
{
	FilenameList list;
	m_localFileSystem.getFileListInDirectory("", "sdl3device_test\\", "*.ini", list, TRUE);
	std::set<std::string> expected;
	expected.insert("sdl3device_test\\Data\\INI\\Foo.ini");
	expected.insert("sdl3device_test\\Data\\INI\\Object\\Bar.INI");
	EXPECT_EQ(names(list), expected);

	// without the subfolders, and with the folder spelled in another case
	FilenameList top;
	m_localFileSystem.getFileListInDirectory("DATA\\", "sdl3device_test\\", "*.*", top, FALSE);
	std::set<std::string> expectedTop;
	expectedTop.insert("sdl3device_test\\DATA\\Readme.txt");
	EXPECT_EQ(names(top), expectedTop);
}

TEST_F(SDL3FileSystemTest, FindsFilesInAnyCase)
{
	EXPECT_TRUE(m_localFileSystem.doesFileExist("sdl3device_test\\data\\ini\\FOO.INI"));
	EXPECT_TRUE(m_localFileSystem.doesFileExist("sdl3device_test/Data/INI"));
	EXPECT_FALSE(m_localFileSystem.doesFileExist("sdl3device_test\\Data\\Missing.ini"));
	EXPECT_FALSE(m_localFileSystem.doesFileExist(""));

	File *file = m_localFileSystem.openFile("SDL3DEVICE_TEST\\data\\ini\\object\\bar.ini", File::READ | File::BINARY);
	ASSERT_TRUE(file != NULL);
	char buffer[8] = {0};
	EXPECT_EQ(file->read(buffer, sizeof(buffer)), 3);
	EXPECT_STREQ(buffer, "bar");
	file->close();

	EXPECT_TRUE(m_localFileSystem.openFile("sdl3device_test\\Data\\Missing.ini", File::READ) == NULL);
	EXPECT_TRUE(m_localFileSystem.openFile("", File::READ) == NULL);
}

TEST_F(SDL3FileSystemTest, WritesIntoNewFolders)
{
	File *file = m_localFileSystem.openFile("sdl3device_test\\Save\\Slot1\\game.sav", File::WRITE | File::CREATE | File::BINARY);
	ASSERT_TRUE(file != NULL);
	EXPECT_EQ(file->write("saved", 5), 5);
	file->close();

	size_t size = 0;
	void *data = SDL_LoadFile("sdl3device_test/Save/Slot1/game.sav", &size);
	ASSERT_TRUE(data != NULL);
	EXPECT_EQ(std::string((const char *)data, size), "saved");
	SDL_free(data);
}

TEST_F(SDL3FileSystemTest, GivesFileInfoAsWin32)
{
	FileInfo info;
	ASSERT_TRUE(m_localFileSystem.getFileInfo("sdl3device_test\\DATA\\readme.TXT", &info));
	EXPECT_EQ(info.sizeHigh, 0);
	EXPECT_EQ(info.sizeLow, 6);
	// a FILETIME (100 ns since 1601) of after 2020
	EXPECT_GT((Uint32)info.timestampHigh, 0x01D5C000u);

	EXPECT_FALSE(m_localFileSystem.getFileInfo("sdl3device_test\\Data\\Missing.txt", &info));
}

TEST_F(SDL3FileSystemTest, CreatesDirectoriesAsWin32)
{
	EXPECT_TRUE(m_localFileSystem.createDirectory("sdl3device_test\\Maps"));
	EXPECT_FALSE(m_localFileSystem.createDirectory("sdl3device_test\\maps"));	// there already
	EXPECT_FALSE(m_localFileSystem.createDirectory(""));
}

TEST_F(SDL3FileSystemTest, ReadsBigFiles)
{
	SDL3BIGFileSystem bigFileSystem;
	ASSERT_TRUE(bigFileSystem.loadBigFilesFromDirectory("sdl3device_test\\", "*.big"));

	EXPECT_TRUE(bigFileSystem.doesFileExist("data\\ini\\ARCHIVED.INI"));
	EXPECT_FALSE(bigFileSystem.doesFileExist("data\\ini\\Foo.ini"));

	File *file = bigFileSystem.openFile("Data\\INI\\Archived.ini", File::READ);
	ASSERT_TRUE(file != NULL);
	char buffer[8] = {0};
	EXPECT_EQ(file->read(buffer, sizeof(buffer)), 5);
	EXPECT_STREQ(buffer, "hello");
	file->close();

	FileInfo info;
	ASSERT_TRUE(bigFileSystem.getFileInfo("data\\other.txt", &info));
	EXPECT_EQ(info.sizeLow, 6);

	FilenameList list;
	bigFileSystem.getFileListInDirectory("data\\", "", "*.ini", list, TRUE);
	EXPECT_EQ(list.size(), 1u);

	EXPECT_STREQ(bigFileSystem.getArchiveFilenameForFile("data\\other.txt").str(), "sdl3device_test\\Test.BIG");
}

TEST(SDL3AnimatedCursor, ReadsFramesStepsAndPadding)
{
	std::string ani = makeAnimatedCursor();
	SDL3AnimatedCursor cursor;
	ASSERT_TRUE(cursor.load(ani.data(), ani.size()));
	ASSERT_EQ(cursor.getNumFrames(), 2);
	ASSERT_EQ(cursor.getNumSteps(), 3);
	EXPECT_EQ(cursor.getStepFrame(0), 1);
	EXPECT_EQ(cursor.getStepFrame(1), 0);
	EXPECT_EQ(cursor.getStepFrame(2), 1);

	// 6, 12 and 6 jiffies of 1/60 s, then again
	EXPECT_EQ(cursor.getStepAt(0), 0);
	EXPECT_EQ(cursor.getStepAt(99), 0);
	EXPECT_EQ(cursor.getStepAt(100), 1);
	EXPECT_EQ(cursor.getStepAt(299), 1);
	EXPECT_EQ(cursor.getStepAt(300), 2);
	EXPECT_EQ(cursor.getStepAt(399), 2);
	EXPECT_EQ(cursor.getStepAt(400), 0);

	SDL_Surface *red = cursor.getFrameSurface(0);
	ASSERT_EQ(red->w, 32);
	ASSERT_EQ(red->h, 32);
	EXPECT_EQ(pixelAt(red, 0, 0) >> 24, 0u);	// masked
	EXPECT_EQ(pixelAt(red, 1, 0), 0xFFFF0000u);
	EXPECT_EQ(pixelAt(red, 31, 31), 0xFFFF0000u);
	EXPECT_EQ(pixelAt(cursor.getFrameSurface(1), 0, 1), 0xFF00FF00u);
	EXPECT_EQ(cursor.getHotSpotX(0), 5);
	EXPECT_EQ(cursor.getHotSpotY(0), 7);
}

TEST(SDL3AnimatedCursor, ReadsCursorsWithoutAnimation)
{
	std::string cur = makeCursor(1);
	SDL3AnimatedCursor cursor;
	ASSERT_TRUE(cursor.load(cur.data(), cur.size()));
	ASSERT_EQ(cursor.getNumFrames(), 1);
	ASSERT_EQ(cursor.getNumSteps(), 1);
	EXPECT_EQ(cursor.getStepAt(0), 0);
	EXPECT_EQ(cursor.getStepAt(5000), 0);
	EXPECT_EQ(pixelAt(cursor.getFrameSurface(0), 1, 0), 0xFFFF0000u);
	EXPECT_EQ(cursor.getHotSpotX(0), 5);
	EXPECT_EQ(cursor.getHotSpotY(0), 7);
}

// Beam.ani of The Battle for Middle-earth: an icon with a reserved field that isn't 0
TEST(SDL3AnimatedCursor, ReadsIconsAsCursors)
{
	std::string icon = makeCursor(1);
	icon[1] = 2;	// reserved
	icon[2] = 1;	// type: icon
	SDL3AnimatedCursor cursor;
	ASSERT_TRUE(cursor.load(icon.data(), icon.size()));
	EXPECT_EQ(pixelAt(cursor.getFrameSurface(0), 1, 0), 0xFFFF0000u);
	EXPECT_EQ(cursor.getHotSpotX(0), 16);
	EXPECT_EQ(cursor.getHotSpotY(0), 16);
}

TEST(SDL3AnimatedCursor, RefusesOtherFiles)
{
	SDL3AnimatedCursor cursor;
	EXPECT_FALSE(cursor.load("RIFF\0\0\0\0WAVE", 12));
	EXPECT_FALSE(cursor.load("", 0));

	// cut off in the middle of the frames
	std::string ani = makeAnimatedCursor();
	ani.resize(ani.size() - 100);
	EXPECT_FALSE(cursor.load(ani.data(), ani.size()));
}

TEST(SDL3AnimatedCursor, LoadsTheCursorsOfTheGame)
{
	const char *folder = SDL_getenv("RTS_TEST_CURSORS");
	if (folder == NULL || folder[0] == 0)
		GTEST_SKIP() << "RTS_TEST_CURSORS is not set";

	int count = 0;
	char **files = SDL_GlobDirectory(folder, "*.ani", SDL_GLOB_CASEINSENSITIVE, &count);
	ASSERT_TRUE(files != NULL);
	ASSERT_GT(count, 0);
	std::cout << "[          ] " << count << " cursors in " << folder << std::endl;
	for (int i = 0; i < count; ++i) {
		std::string path = std::string(folder) + "/" + files[i];
		size_t size = 0;
		void *data = SDL_LoadFile(path.c_str(), &size);
		ASSERT_TRUE(data != NULL) << path;
		SDL3AnimatedCursor cursor;
		EXPECT_TRUE(cursor.load(data, size)) << path;
		EXPECT_GT(cursor.getNumSteps(), 0) << path;
		for (int frame = 0; frame < cursor.getNumFrames(); ++frame)
			EXPECT_EQ(cursor.getFrameSurface(frame)->w, 32) << path;
		SDL_free(data);
	}
	SDL_free(files);
}

TEST(SDL3Keyboard, MapsScancodesToDirectInputKeys)
{
	EXPECT_EQ(SDL3Keyboard::keyFromScancode(SDL_SCANCODE_A), KEY_A);
	EXPECT_EQ(SDL3Keyboard::keyFromScancode(SDL_SCANCODE_0), KEY_0);
	EXPECT_EQ(SDL3Keyboard::keyFromScancode(SDL_SCANCODE_RETURN), KEY_ENTER);
	EXPECT_EQ(SDL3Keyboard::keyFromScancode(SDL_SCANCODE_KP_ENTER), KEY_KPENTER);
	EXPECT_EQ(SDL3Keyboard::keyFromScancode(SDL_SCANCODE_RSHIFT), KEY_RSHIFT);
	EXPECT_EQ(SDL3Keyboard::keyFromScancode(SDL_SCANCODE_F12), KEY_F12);
	EXPECT_EQ(SDL3Keyboard::keyFromScancode(SDL_SCANCODE_UNKNOWN), KEY_NONE);

	// no two scan codes give the same key
	std::set<int> keys;
	int mapped = 0;
	for (int scancode = 0; scancode < SDL_SCANCODE_COUNT; ++scancode) {
		UnsignedByte key = SDL3Keyboard::keyFromScancode((SDL_Scancode)scancode);
		if (key != KEY_NONE) {
			EXPECT_TRUE(keys.insert(key).second) << "scancode " << scancode;
			++mapped;
		}
	}
	EXPECT_EQ(mapped, 105);
}

// The names of the players in the slot list of a game (GameInfo.cpp).
TEST(ThreadUtils, Utf8)
{
	const std::basic_string<WideChar> name = MultiByteToWideCharSingleLine("a-1\n\xc3\xa4");
	ASSERT_EQ(name.size(), 5u);
	EXPECT_EQ(name[0], WideChar('a'));
	EXPECT_EQ(name[3], WideChar(' '));
	EXPECT_EQ(name[4], WideChar(0xe4));
	EXPECT_EQ(WideCharStringToMultiByte(name.c_str()), "a-1 \xc3\xa4");
	EXPECT_TRUE(MultiByteToWideCharSingleLine("").empty());
}
