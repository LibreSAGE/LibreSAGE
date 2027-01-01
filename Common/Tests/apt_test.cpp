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

// The Apt library (Common/Libraries/Source/Apt), which plays the user interface of The Battle for
// Middle-earth. Data/AptTest.py makes the movie of these tests, because those of the games cannot
// be part of the repository. With RTS_TEST_BFME, RTS_TEST_BFME2 or RTS_TEST_ROTWK set to the
// folder of The Battle for Middle-earth, its sequel or The Rise of the Witch-king (the one with the
// .big files), all movies of the game are played.

#include <gtest/gtest.h>

#include <cctype>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <iterator>
#include <map>
#include <string>
#include <vector>

#include <Apt/Apt.h>
#include <Apt/AptValueFactory.h>

#ifdef RTS_SDL3
#include "Lib/BaseType.h"
#include "Common/GameMemory.h"
#include <file/File.h>
#include <file/FileSystem.h>
#include <file/SDL3BIGFileSystem.h>
#include <file/SDL3LocalFileSystem.h>
#endif

namespace
{

const unsigned int FRAME_TIME = 33;

// What the game does for the library: it loads the files and draws. Here the calls are counted.
struct Host
{
	std::vector<std::pair<std::string, AptFilePtr>> requests;
	std::map<std::string, AptFilePtr> files;
	std::vector<std::string> missing;
	std::vector<std::string> failures;
	std::vector<std::string> traces;
	std::vector<std::string> commands;
	std::vector<std::string> strings; // text drawn since the last clear
	std::vector<int> units;           // shapes drawn since the last clear
	std::vector<AptMatrix> matrices;  // the position of each shape
	std::vector<AptCXForm> colours;   // the colour of each shape
	AptMatrix matrix;
	AptCXForm colour;
	int loadedUnits = 0;
	int freedUnits = 0;
	int loadedTextures = 0;
	int freedTextures = 0;
	int animations = 0; // movies the library did not free yet
	int constants = 0;  // .const files the library did not free yet
	int texts = 0;      // strings the library did not free yet
	size_t allocations = 0;
	std::map<std::string, std::string> externs;
};

Host *TheHost = NULL;

void *copyOf(const std::vector<char>& data)
{
	void *copy = malloc(data.size());
	memcpy(copy, data.data(), data.size());
	return copy;
}

void *hostAlloc(size_t size) { ++TheHost->allocations; return malloc(size); }
void hostFree(void *data) { if (data) --TheHost->allocations; free(data); }
void hostAssert(const char *expression, const char *file, unsigned int line)
{
	TheHost->failures.push_back(std::filesystem::path(file).filename().string() + ":" + std::to_string(line) + ": " + expression);
}
void hostBackground(unsigned int) {}
void hostPrint(const char *format, ...)
{
	char text[4096];
	va_list args;
	va_start(args, format);
	vsnprintf(text, sizeof(text), format, args);
	va_end(args);
	TheHost->traces.push_back(text);
}
void hostSavedInput(AptSavedInputRecord *, int) {}
void hostScreenGrab(const char *) {}
void hostLoadAnimation(const char *name, AptFilePtr file) { TheHost->requests.push_back(std::make_pair(std::string(name), file)); }
void hostFreeAnimation(void *data) { --TheHost->animations; free(data); }
void hostFreeConstants(void *data) { --TheHost->constants; free(data); }
void hostCommand(const char *command, const char *params) { TheHost->commands.push_back(std::string(command) + " " + params); }
AptValue *hostLoadVariables(const char *) { return NULL; }
void hostSetExtern(const char *name, const char *value) { TheHost->externs[name] = value; }
AptValue *hostGetExtern(const char *name) { return AptValueFactory::CreateString(TheHost->externs[name].c_str()); }
void hostSendVariables(const char *, const char *, const char *, const char *, int) {}
AptAssetString hostAllocString(AptAllocateStringParameters *parameters)
{
	++TheHost->texts;
	return new std::string(parameters->szString ? parameters->szString : "");
}
void hostFreeString(AptAssetString string, unsigned int) { --TheHost->texts; delete (std::string *)string; }
void hostDrawString(AptAssetString string, AptMaskRenderOperation, int) { TheHost->strings.push_back(*(std::string *)string); }
AptAssetSound hostLoadSound(AptAnimationUserData, int, const char *) { return NULL; }
void hostFreeSound(AptAssetSound) {}
void hostStartSound(AptAssetSound, const char *) {}
void hostStartStream(AptAnimationUserData, int) {}
AptAssetTexture hostLoadTexture(AptAnimationUserData, int id) { ++TheHost->loadedTextures; return (AptAssetTexture)(intptr_t)(id + 1); }
void hostFreeTexture(AptAssetTexture) { ++TheHost->freedTextures; }
void hostBindTexture(AptAnimationUserData, int, AptAssetTexture) {}
AptAssetRenderingUnit hostLoadUnit(AptAnimationUserData, int id) { ++TheHost->loadedUnits; return (AptAssetRenderingUnit)(intptr_t)(id + 1); }
void hostFreeUnit(AptAssetRenderingUnit) { ++TheHost->freedUnits; }
void hostMatrix(const AptMatrix *matrix) { TheHost->matrix = *matrix; }
void hostColour(const AptCXForm *colour) { TheHost->colour = *colour; }
void hostDrawUnit(AptAssetRenderingUnit unit, AptMaskRenderOperation, int)
{
	TheHost->units.push_back((int)(intptr_t)unit - 1);
	TheHost->matrices.push_back(TheHost->matrix);
	TheHost->colours.push_back(TheHost->colour);
}
void hostCustomControl(const char *, const char *, AptAssetRenderingUnit, const char *, AptMaskRenderOperation, int) {}
int hostHitTest(float, float, AptAssetMoiveClip) { return 0; }
void hostClock(AptSysClock *clock, bool)
{
	memset(clock, 0, sizeof(*clock));
	clock->Year = 2004;
	clock->Month = 12;
	clock->Date = 6;
	clock->Hour = 13;
}
int hostBytes(const char *, AptGetBytesEnum) { return 100; }
float hostHeight() { return 768.0f; }
float hostWidth() { return 1024.0f; }

// The library ignores the case of the names of files.
std::string lowerCase(std::string name)
{
	for (char& c : name)
		c = (char)tolower((unsigned char)c);
	return name;
}

std::string listOf(const std::vector<std::string>& lines)
{
	std::string list;
	for (size_t i = 0; i < lines.size() && i < 10; ++i)
		list += "\n  " + lines[i];
	return list;
}

class AptTest : public ::testing::Test
{
protected:
	virtual void SetUp() { start(); }
	virtual void TearDown() { stop(); }

	void start(void)
	{
		TheHost = &m_host;
		gAptFuncs = AptUserFunctions();
		gAptFuncs.pfnMemAlloc = hostAlloc;
		gAptFuncs.pfnMemFree = hostFree;
		gAptFuncs.pfnAssertFail = hostAssert;
		gAptFuncs.pfnSetBackgroundColour = hostBackground;
		gAptFuncs.pfnDebugPrint = hostPrint;
		gAptFuncs.pfnDebugAddSavedInput = hostSavedInput;
		gAptFuncs.pfnDebugSetScreenGrabPending = hostScreenGrab;
		gAptFuncs.pfnLoadAnimation = hostLoadAnimation;
		gAptFuncs.pfnFreeAnimation = hostFreeAnimation;
		gAptFuncs.pfnFreeConstantTable = hostFreeConstants;
		gAptFuncs.pfnCommand = hostCommand;
		gAptFuncs.pfnLoadVariables = hostLoadVariables;
		gAptFuncs.pfnSetExternVariable = hostSetExtern;
		gAptFuncs.pfnGetExternVariable = hostGetExtern;
		gAptFuncs.pfnSendVariables = hostSendVariables;
		gAptFuncs.pfnAllocateString = hostAllocString;
		gAptFuncs.pfnDeallocateString = hostFreeString;
		gAptFuncs.pfnDrawString = hostDrawString;
		gAptFuncs.pfnLoadSound = hostLoadSound;
		gAptFuncs.pfnFreeSound = hostFreeSound;
		gAptFuncs.pfnStartSound = hostStartSound;
		gAptFuncs.pfnStartSoundStream = hostStartStream;
		gAptFuncs.pfnLoadTexture = hostLoadTexture;
		gAptFuncs.pfnFreeTexture = hostFreeTexture;
		gAptFuncs.pfnBindTexture = hostBindTexture;
		gAptFuncs.pfnLoadRenderingUnit = hostLoadUnit;
		gAptFuncs.pfnFreeRenderingUnit = hostFreeUnit;
		gAptFuncs.pfnSetVertexMatrix = hostMatrix;
		gAptFuncs.pfnSetColourTransform = hostColour;
		gAptFuncs.pfnDrawRenderingUnit = hostDrawUnit;
		gAptFuncs.pfnCustomControlRender = hostCustomControl;
		gAptFuncs.pfnPointHitTest = hostHitTest;
		gAptFuncs.pfnGetRealTimeClock = hostClock;
		gAptFuncs.pfnGetBytesTotal = hostBytes;
		gAptFuncs.pfnGetBytesLoaded = hostBytes;
		gAptFuncs.pfnGetStageHeight = hostHeight;
		gAptFuncs.pfnGetStageWidth = hostWidth;

		AptInitParmsT parameters;
		// Some movies of the games need more than the defaults.
		parameters.iMaxNewMovieClipsPerFrame = 1024;
		parameters.iActionPoolSize = 1024;
		AptAllocatorInitialize();
		AptInitialize(&parameters);
	}

	// Everything the library got has to be back after this.
	void stop(void)
	{
		m_host.files.clear();
		m_host.requests.clear();
		AptShutdown();
		AptAllocatorShutdown();
		EXPECT_EQ(m_host.animations, 0);
		EXPECT_EQ(m_host.constants, 0);
		EXPECT_EQ(m_host.texts, 0);
		EXPECT_EQ(m_host.freedUnits, m_host.loadedUnits);
		EXPECT_EQ(m_host.freedTextures, m_host.loadedTextures);
		EXPECT_EQ(m_host.allocations, 0u);
		EXPECT_TRUE(m_host.failures.empty()) << m_host.failures.size() << " assertions:" << listOf(m_host.failures);
		TheHost = NULL;
		m_host = Host();
	}

	virtual bool readFile(const std::string& name, std::vector<char> *data)
	{
		std::ifstream file(RTS_SOURCE_DIR "/Common/Tests/Data/" + name, std::ios::binary);
		data->assign(std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>());
		return !data->empty();
	}

	// Hands over the files the library asked for.
	void finishLoads(void)
	{
		std::vector<std::pair<std::string, AptFilePtr>> requests;
		requests.swap(m_host.requests);
		for (auto& request : requests)
		{
			std::vector<char> movie, constants;
			if (!readFile(request.first + ".apt", &movie) || !readFile(request.first + ".const", &constants))
			{
				m_host.missing.push_back(request.first);
				continue;
			}
			m_host.files[lowerCase(request.first)] = request.second;
			++m_host.animations;
			++m_host.constants;
			void *data = copyOf(movie);
			AptCompleteAnimationAsyncLoad(request.second, data, copyOf(constants), data);
		}
	}

	void play(int frames)
	{
		for (int i = 0; i < frames; ++i)
		{
			finishLoads();
			AptUpdate(FRAME_TIME);
			m_host.units.clear();
			m_host.matrices.clear();
			m_host.colours.clear();
			m_host.strings.clear();
			AptRender(FRAME_TIME);
		}
	}

	bool isLoaded(const std::string& name)
	{
		auto file = m_host.files.find(lowerCase(name));
		return file != m_host.files.end() && AptIsFileLoaded(file->second);
	}

	Host m_host;
};

TEST_F(AptTest, StartsAndStops)
{
	play(3);
	EXPECT_TRUE(m_host.units.empty());
	stop();
	start();
	play(1);
	AptReset();
	play(1);
}

// The movie of Data/AptTest.py: a red box at 10, 20 and a script with a function for each behaviour.
class AptMovieTest : public AptTest
{
protected:
	virtual void SetUp()
	{
		AptTest::SetUp();
		AptLoadAnimation("AptTest", "_level0");
		play(2);
		ASSERT_TRUE(isLoaded("AptTest"));
	}

	std::string call(const char *function)
	{
		char result[256] = "";
		AptCallFunction(function, result);
		return result;
	}

	void mouse(int x, int y, AptInputState state)
	{
		AptSetMousePosition(x, y);
		AptAddToInputQueue(AptInputType_MouseButton0, state, AptInputController_Mouse);
		play(2); // the scripts of a frame run before its inputs are handled
	}
};

TEST_F(AptMovieTest, DrawsTheShapes)
{
	m_host.files.clear();
	AptReset();
	AptLoadAnimation("AptTest", "_level0");
	std::vector<float> positions;
	for (int i = 0; i < 6; ++i)
	{
		play(1);
		if (m_host.units.empty())
			continue;
		ASSERT_EQ(m_host.units, std::vector<int>(1, 1));
		EXPECT_FLOAT_EQ(m_host.matrices[0].a, 1.0f);
		EXPECT_FLOAT_EQ(m_host.matrices[0].ty, 20.0f);
		if (positions.empty() || positions.back() != m_host.matrices[0].tx)
			positions.push_back(m_host.matrices[0].tx);
	}
	// The second frame moves the box and stops.
	EXPECT_EQ(positions, (std::vector<float>{10.0f, 30.0f}));
	EXPECT_EQ(AptDebugGetNumFrames(0), 2);
	EXPECT_FALSE(AptDebugIsPlaying(0));

	int width = 0, height = 0;
	AptGetAnimationSize(&width, &height);
	EXPECT_EQ(width, 1024);
	EXPECT_EQ(height, 768);
}

TEST_F(AptMovieTest, CallsGlobalMethods)
{
	EXPECT_EQ(call("callsGlobalMethod"), "global");
}

TEST_F(AptMovieTest, DeletesVariablesOfPaths)
{
	EXPECT_EQ(call("deletesGlobalVariable"), "undefined");
	EXPECT_EQ(call("deletesMember"), "undefined");
}

TEST_F(AptMovieTest, PrefersBuiltInObjects)
{
	EXPECT_EQ(call("prefersBuiltInObjects"), "3");
}

TEST_F(AptMovieTest, FindsObjects)
{
	play(2);
	EXPECT_EQ(call("findsObjectOfPath"), "30");
}

TEST_F(AptMovieTest, HasTheClassesOfTheGame)
{
	EXPECT_EQ(call("readsDate"), "2004");
	EXPECT_EQ(call("readsStage"), "1024");
	EXPECT_EQ(call("cutsString"), "earth");
}

TEST_F(AptMovieTest, ColoursGoTo255)
{
	call("coloursBox");
	play(1);
	ASSERT_EQ(m_host.colours.size(), 1u);
	EXPECT_EQ(m_host.colours[0].scale.GetR(), 255);
	EXPECT_EQ(m_host.colours[0].scale.GetG(), 51);
	EXPECT_EQ(m_host.colours[0].scale.GetB(), 0);
}

TEST_F(AptMovieTest, DrawsText)
{
	EXPECT_TRUE(m_host.strings.empty());
	EXPECT_EQ(call("writesText"), "There");
	play(2);
	EXPECT_EQ(m_host.strings, std::vector<std::string>(1, "There"));
}

TEST_F(AptMovieTest, SendsCommands)
{
	play(2);
	mouse(600, 600, AptInputState_Pressed);
	mouse(600, 600, AptInputState_Released);
	EXPECT_TRUE(m_host.commands.empty());
	mouse(50, 40, AptInputState_Pressed);
	EXPECT_TRUE(m_host.commands.empty());
	mouse(50, 40, AptInputState_Released);
	EXPECT_EQ(m_host.commands, std::vector<std::string>(1, "Clicked box"));
}

#ifdef RTS_SDL3
// Plays every movie of a game on top of AptLevel0, as the game does.
class AptGameTest : public AptTest
{
protected:
	virtual void SetUp()
	{
		TheFileSystem = new FileSystem;
		TheLocalFileSystem = new SDL3LocalFileSystem;
		TheArchiveFileSystem = new SDL3BIGFileSystem;
	}
	virtual void TearDown()
	{
		delete TheArchiveFileSystem;
		TheArchiveFileSystem = NULL;
		delete TheLocalFileSystem;
		TheLocalFileSystem = NULL;
		delete TheFileSystem;
		TheFileSystem = NULL;
	}

	virtual bool readFile(const std::string& name, std::vector<char> *data)
	{
		File *file = TheArchiveFileSystem->openFile(name.c_str(), File::READ | File::BINARY);
		if (file == NULL)
			return false;
		data->resize(file->size());
		bool isRead = !data->empty() && file->read(data->data(), (Int)data->size()) == (Int)data->size();
		file->close();
		return isRead;
	}

	// gameData: the variable with the folder of the game.
	void playMovies(const char *gameData)
	{
		const char *folder = getenv(gameData);
		if (folder == NULL || folder[0] == 0)
			GTEST_SKIP() << gameData << " is not set";
		std::string path = folder;
		if (path.back() != '/' && path.back() != '\\')
			path += '/';
		ASSERT_TRUE(TheArchiveFileSystem->loadBigFilesFromDirectory(path.c_str(), "*.big")) << path;

		FilenameList files;
		TheArchiveFileSystem->getFileListInDirectory("", "", "*.apt", files, FALSE);
		ASSERT_GT(files.size(), 0u);
		std::cout << "[          ] " << files.size() << " movies" << std::endl;
		for (const AsciiString& file : files)
		{
			std::string movie = std::filesystem::path(file.str()).stem().string();
			SCOPED_TRACE(movie);
			start();
			m_host.externs["InGame"] = "1"; // without it the movies play a demonstration
			AptLoadAnimation("aptlevel0", "_level0");
			play(10);
			EXPECT_TRUE(isLoaded("aptlevel0"));
			if (movie != "aptlevel0")
				AptLoadAnimation(movie.c_str(), "_level1");
			play(100);
			EXPECT_TRUE(isLoaded(movie)) << "missing files:" << listOf(m_host.missing);
			stop();
		}
	}
};

TEST_F(AptGameTest, PlaysTheMoviesOfBattleForMiddleEarth) { playMovies("RTS_TEST_BFME"); }
TEST_F(AptGameTest, PlaysTheMoviesOfBattleForMiddleEarth2) { playMovies("RTS_TEST_BFME2"); }
TEST_F(AptGameTest, PlaysTheMoviesOfRiseOfTheWitchKing) { playMovies("RTS_TEST_ROTWK"); }
#endif // RTS_SDL3

} // namespace
