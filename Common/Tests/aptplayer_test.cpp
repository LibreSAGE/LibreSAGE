/*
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

// The player of the user interface of The Battle for Middle-earth (AptPlayer.cpp), with the drawing
// (W3DAptAux.cpp, W3DAptRenderer.cpp) and the quit menu (AptQuitMenu.cpp). The movie in Data, that of
// apt_test.cpp, is played with shapes that are written here. With RTS_TEST_BFME set to the folder of
// the game, its quit menu is opened, drawn and clicked. With RTS_TEST_PICTURES set to a folder, what was
// drawn is saved there.

#include <gtest/gtest.h>

#include <filesystem>
#include <fstream>
#include <map>
#include <string>
#include <vector>

#include <SDL3/SDL.h>

#include "PreRTS.h"

#include <Apt/Apt.h>
#include <file/SDL3BIGFileSystem.h>
#include <file/SDL3LocalFileSystem.h>

#include "Common/FileSystem.h"
#include "Common/GlobalData.h"
#include "Common/NameKeyGenerator.h"
#include "GameClient/GameText.h"
#include "GameClient/GUI/AptPlayer.h"
#include "GameClient/GUI/GUICallbacks/Apt/AptQuitMenu.h"
#include "GameLogic/GameLogic.h"
#include "W3DDevice/GameClient/GUI/W3DAptAux.h"
#include "W3DDevice/GameClient/W3DDisplayStringManager.h"
#include "W3DDevice/GameClient/W3DFileSystem.h"
#include "W3DDevice/GameClient/W3DGameFont.h"
#include "WW3D2/assetmgr.h"
#include "WW3D2/dx8wrapper.h"
#include "WW3D2/surfaceclass.h"
#include "WW3D2/ww3d.h"
#include "wwmath.h"

namespace
{

const UnsignedInt FRAME_TIME = 33;
const int WIDTH = 1024;
const int HEIGHT = 768;

// The texts of the game, without its file.
class FakeGameText : public GameTextInterface
{
public:
	virtual void init(void) {}
	virtual void reset(void) {}
	virtual void update(void) {}
	virtual UnicodeString fetch(const Char *label, Bool *exists) { return fetch(AsciiString(label), exists); }
	virtual UnicodeString fetch(AsciiString label, Bool *exists)
	{
		auto text = texts.find(label.str());
		if (exists)
			*exists = text != texts.end();
		UnicodeString result;
		result.translate(text != texts.end() ? text->second.c_str() : label.str());
		return result;
	}
	virtual AsciiStringVec& getStringsWithLabelPrefix(AsciiString) { return m_none; }
	virtual void initMapStringFile(const AsciiString&) {}

	std::map<std::string, std::string> texts;

private:
	AsciiStringVec m_none;
};

struct Picture
{
	std::vector<unsigned> pixels;
	unsigned at(int x, int y) const { return pixels[y * WIDTH + x] & 0xFFFFFF; }
	// The pixels in the rectangle that are not black
	int count(int x0, int y0, int x1, int y1) const
	{
		int count = 0;
		for (int y = y0; y < y1; ++y)
			for (int x = x0; x < x1; ++x)
				count += at(x, y) != 0;
		return count;
	}
};

class AptPlayerTest : public ::testing::Test
{
protected:
	// The device is started once, which takes a while.
	static void SetUpTestSuite()
	{
		// Assertions do not stop a test, but are in the log next to the program.
		DEBUG_INIT(DEBUG_FLAG_LOG_TO_FILE);
		TheFileSystem = new FileSystem;
		TheLocalFileSystem = new SDL3LocalFileSystem;
		TheArchiveFileSystem = new SDL3BIGFileSystem;
		TheNameKeyGenerator = new NameKeyGenerator;
		TheNameKeyGenerator->init();
		TheWritableGlobalData = new GlobalData;
		TheW3DFileSystem = new W3DFileSystem;
		WWMath::Init();
		s_assets = new WW3DAssetManager;

		SDL_Init(SDL_INIT_VIDEO);
		s_window = SDL_CreateWindow("aptplayer_test", WIDTH, HEIGHT, SDL_WINDOW_HIDDEN);
		void *handle = s_window;
#ifdef _WIN32
		if (s_window)
			handle = SDL_GetPointerProperty(SDL_GetWindowProperties(s_window), SDL_PROP_WINDOW_WIN32_HWND_POINTER, NULL);
#endif
		s_hasDevice = s_window && WW3D::Init(handle) == WW3D_ERROR_OK
			&& WW3D::Set_Render_Device(0, WIDTH, HEIGHT, 32, 1) == WW3D_ERROR_OK;
		WW3D::Set_Thumbnail_Enabled(false);
	}
	static void TearDownTestSuite()
	{
		s_assets->Free_Assets();
		if (WW3D::Is_Initted())
			WW3D::Shutdown();
		delete s_assets;
		SDL_DestroyWindow(s_window);
		SDL_Quit();
		WWMath::Shutdown();
		delete TheW3DFileSystem;
		TheW3DFileSystem = NULL;
		delete TheWritableGlobalData;
		TheWritableGlobalData = NULL;
		delete TheNameKeyGenerator;
		TheNameKeyGenerator = NULL;
		delete TheArchiveFileSystem;
		TheArchiveFileSystem = NULL;
		delete TheLocalFileSystem;
		TheLocalFileSystem = NULL;
		delete TheFileSystem;
		TheFileSystem = NULL;
	}

	virtual void SetUp()
	{
		if (!s_hasDevice)
			GTEST_SKIP() << "there is no Direct3D device";
		TheGameText = &m_texts;
		TheFontLibrary = new W3DFontLibrary;
		TheFontLibrary->init();
		TheDisplayStringManager = new W3DDisplayStringManager;
		TheGameLogic = new GameLogic;
	}
	virtual void TearDown()
	{
		if (!s_hasDevice)
			return;
		delete TheAptPlayer;
		EXPECT_TRUE(TheAptPlayer == NULL);
		delete TheGameLogic;
		TheGameLogic = NULL;
		delete TheDisplayStringManager;
		TheDisplayStringManager = NULL;
		delete TheFontLibrary;
		TheFontLibrary = NULL;
		TheGameText = NULL;
	}

	static void startPlayer(void)
	{
		new AptPlayer(new W3DAptAux);
		TheAptPlayer->init();
	}

	Picture draw(const char *name, const Vector3& background = Vector3(0, 0, 0))
	{
		Picture picture;
		EXPECT_EQ(WW3D::Begin_Render(true, true, background), WW3D_ERROR_OK);
		TheAptPlayer->draw();
		WW3D::End_Render(false);

		SurfaceClass *backBuffer = DX8Wrapper::_Get_DX8_Back_Buffer();
		SurfaceClass::SurfaceDescription description;
		backBuffer->Get_Description(description);
		EXPECT_EQ(description.Width, (unsigned)WIDTH);
		EXPECT_EQ(description.Height, (unsigned)HEIGHT);
		SurfaceClass *copy = new SurfaceClass(DX8Wrapper::_Create_DX8_Surface(WIDTH, HEIGHT, description.Format));
		DX8Wrapper::_Copy_DX8_Rects(backBuffer->Peek_D3D_Surface(), NULL, 0, copy->Peek_D3D_Surface(), NULL);
		int pitch = 0;
		const char *bits = (const char *)copy->Lock(&pitch);
		picture.pixels.resize(WIDTH * HEIGHT);
		for (int y = 0; y < HEIGHT; ++y)
			memcpy(&picture.pixels[y * WIDTH], bits + y * pitch, WIDTH * 4);
		copy->Unlock();
		copy->Release_Ref();
		backBuffer->Release_Ref();

		const char *folder = SDL_getenv("RTS_TEST_PICTURES");
		if (folder && folder[0])
		{
			SDL_Surface *surface = SDL_CreateSurfaceFrom(WIDTH, HEIGHT, SDL_PIXELFORMAT_XRGB8888, picture.pixels.data(), WIDTH * 4);
			SDL_SaveBMP(surface, (std::string(folder) + "/" + name + ".bmp").c_str());
			SDL_DestroySurface(surface);
		}
		return picture;
	}

	static void play(int frames)
	{
		for (int i = 0; i < frames; ++i)
			TheAptPlayer->updateMovies(FRAME_TIME);
	}

	static void click(int x, int y)
	{
		AptSetMousePosition(x, y);
		play(2);
		AptAddToInputQueue(AptInputType_MouseButton0, AptInputState_Pressed, AptInputController_Mouse);
		play(2);
		AptAddToInputQueue(AptInputType_MouseButton0, AptInputState_Released, AptInputController_Mouse);
		play(2);
	}

	FakeGameText m_texts;
	static WW3DAssetManager *s_assets;
	static SDL_Window *s_window;
	static bool s_hasDevice;
};

WW3DAssetManager *AptPlayerTest::s_assets = NULL;
SDL_Window *AptPlayerTest::s_window = NULL;
bool AptPlayerTest::s_hasDevice = false;

// The movie of Data/AptTest.py takes the place of the movie of level 0: a box, which sends the command
// "Clicked", and a text field.
class AptPlayerMovieTest : public AptPlayerTest
{
protected:
	virtual void SetUp()
	{
		AptPlayerTest::SetUp();
		if (IsSkipped())
			return;
		std::filesystem::create_directories("AptLevel0_geometry");
		std::filesystem::path data = RTS_SOURCE_DIR "/Common/Tests/Data";
		for (const char *extension : { ".apt", ".const" })
			std::filesystem::copy_file(data / (std::string("AptTest") + extension), std::string("AptLevel0") + extension,
				std::filesystem::copy_options::overwrite_existing);
		std::ofstream("AptLevel0_geometry/1.ru")
			<< "c\ns s:255:0:0:255\nt 0:0:100:0:100:50\nt 100:50:0:50:0:0\ns l:1:0:255:0:255\nl 0:25:100:25\n";
		startPlayer();
		play(4);
	}
	virtual void TearDown()
	{
		AptPlayerTest::TearDown();
		std::filesystem::remove_all("AptLevel0_geometry");
		std::filesystem::remove("AptLevel0.apt");
		std::filesystem::remove("AptLevel0.const");
	}
};

TEST_F(AptPlayerMovieTest, DrawsShapes)
{
	ASSERT_TRUE(TheAptPlayer->isLevelLoaded(0));
	Picture picture = draw("shapes");
	// The second frame has moved the box to 30, 20.
	EXPECT_EQ(picture.at(35, 30), 0xFF0000u);
	EXPECT_EQ(picture.at(125, 60), 0xFF0000u);
	EXPECT_EQ(picture.count(80, 43, 81, 47), 4);
	EXPECT_TRUE(picture.at(80, 44) == 0x00FF00u || picture.at(80, 45) == 0x00FF00u);
	EXPECT_EQ(picture.at(25, 30), 0u);
	EXPECT_EQ(picture.at(135, 30), 0u);
	EXPECT_EQ(picture.at(35, 75), 0u);
}

TEST_F(AptPlayerMovieTest, SendsCommands)
{
	std::vector<std::string> params;
	TheAptPlayer->AddCommand("Clicked", [&params](const AsciiString& p) { params.push_back(p.str()); });
	click(600, 600);
	EXPECT_TRUE(params.empty());
	click(50, 40);
	EXPECT_EQ(params, std::vector<std::string>(1, "box"));

	TheAptPlayer->RemoveCommand("Clicked");
	click(50, 40);
	EXPECT_EQ(params.size(), 1u);
}

TEST_F(AptPlayerMovieTest, CommandCanRemoveItself)
{
	int calls = 0;
	std::string text = "a text that does not fit into the function itself";
	TheAptPlayer->AddCommand("Clicked", [&calls, text](const AsciiString&) {
		TheAptPlayer->RemoveCommand("Clicked");
		calls += text.size() == 49;
	});
	click(50, 40);
	EXPECT_EQ(calls, 1);
}

TEST_F(AptPlayerMovieTest, HasExterns)
{
	// Also in the menus
	EXPECT_STREQ(TheAptPlayer->GetExtern("InGame").str(), "1");

	Int id = 0;
	AsciiString written;
	TheAptPlayer->AddExternHandler("Volume", [&](Int callbackID, AsciiString *value, Bool lvalue) {
		id = callbackID;
		if (lvalue)
			written = *value;
		else
			*value = "7";
	}, 3);
	TheAptPlayer->SetExtern("Volume", "5");
	EXPECT_STREQ(written.str(), "5");
	EXPECT_EQ(id, 3);
	EXPECT_STREQ(TheAptPlayer->GetExtern("Volume").str(), "7");
	TheAptPlayer->RemoveExternHandler("Volume");
}

TEST_F(AptPlayerMovieTest, FindsTexts)
{
	m_texts.texts["APT:Pause"] = "Pause";
	UnicodeString text;
	EXPECT_FALSE(TheAptPlayer->findString("APT:Nothing", &text));
	EXPECT_TRUE(TheAptPlayer->findString("APT:Pause", &text));
	EXPECT_EQ(text.compare(L"Pause"), 0);
	AptDefineString("APT:Pause", UnicodeString(L"Menu"));
	EXPECT_TRUE(TheAptPlayer->findString("APT:Pause", &text));
	EXPECT_EQ(text.compare(L"Menu"), 0);
	AptSetString("APT:Pause", UnicodeString(L"Other"));
	EXPECT_TRUE(TheAptPlayer->findString("APT:Pause", &text));
	EXPECT_EQ(text.compare(L"Other"), 0);
	AptRemoveString("APT:Pause");
	EXPECT_TRUE(TheAptPlayer->findString("APT:Pause", &text));
	EXPECT_EQ(text.compare(L"Pause"), 0);
}

TEST_F(AptPlayerMovieTest, DrawsTheTextOfALabel)
{
	m_texts.texts["APT:Pause"] = "Wait";
	m_texts.texts["GUI:Menu"] = "Wait";
	const Vector3 grey(0.5f, 0.5f, 0.5f);  // for the black shadow
	Picture empty = draw("text_none", grey);
	auto drawText = [&](const char *text) {
		AptSetInternalVariable("label.text", text);
		play(1);
		return draw("text", grey).pixels;
	};
	TheAptPlayer->CallFunction(0, "writesText");
	// Without a color, the library makes the text transparent.
	AptSetInternalVariable("label.textColor", "16777215");
	play(1);
	std::vector<unsigned> expected = drawText("Wait");
	EXPECT_NE(expected, empty.pixels);
	EXPECT_EQ(drawText("$Pause"), expected);
	EXPECT_EQ(drawText("$GUI:Menu"), expected);
	EXPECT_NE(drawText("$Nothing"), expected);
	std::vector<unsigned> shadow = drawText("$Pause&dropshadow");
	EXPECT_NE(shadow, expected);
	EXPECT_EQ(drawText("Wait&dropShadow"), shadow);

	// A text that is shown already changes with its label.
	EXPECT_EQ(drawText("$Pause"), expected);
	AptDefineString("APT:Pause", UnicodeString(L"Go"));
	play(1);
	EXPECT_NE(draw("text_changed", grey).pixels, expected);
	AptRemoveString("APT:Pause");
	play(1);
	EXPECT_EQ(draw("text", grey).pixels, expected);
}

TEST_F(AptPlayerMovieTest, CallsFunctionsOfALevel)
{
	EXPECT_STREQ(TheAptPlayer->CallFunction(0, "readsStage").str(), "1024");
	EXPECT_STREQ(TheAptPlayer->CallFunction(0, "writesText").str(), "There");
	EXPECT_STREQ(TheAptPlayer->CallFunction(5, "readsStage").str(), "");
}

TEST_F(AptPlayerMovieTest, AddsAndRemovesLevels)
{
	EXPECT_EQ(TheAptPlayer->GetLevelIndex("aptlevel0.apt"), 0);
	EXPECT_EQ(TheAptPlayer->GetLevelIndex("AptLevel1.apt"), (Int)AptPlayer::NO_LEVEL);
	for (const char *extension : { ".apt", ".const" })
		std::filesystem::copy_file(std::string("AptLevel0") + extension, std::string("AptLevel0_geometry/Second") + extension);
	std::filesystem::create_directories("AptLevel0_geometry/Second_geometry");
	std::filesystem::copy_file("AptLevel0_geometry/1.ru", "AptLevel0_geometry/Second_geometry/1.ru");

	for (int i = 0; i < 3; ++i)
	{
		Int level = TheAptPlayer->AddLevel("AptLevel0_geometry/Second.apt");
		EXPECT_EQ(level, 1);
		EXPECT_FALSE(TheAptPlayer->isLevelLoaded(level));
		TheAptPlayer->SetFocus(level);
		play(3);
		EXPECT_TRUE(TheAptPlayer->isLevelLoaded(level));
		EXPECT_EQ(TheAptPlayer->getFocusLevel(), level);
		TheAptPlayer->RemoveLevel(level);
		EXPECT_EQ(TheAptPlayer->getFocusLevel(), (Int)AptPlayer::NO_LEVEL);
		// The next movie can take the level at once.
		if (i != 1)
			play(2);
		EXPECT_FALSE(TheAptPlayer->isLevelLoaded(level));
	}
	EXPECT_TRUE(TheAptPlayer->isLevelLoaded(0));
}

// The quit menu of the game
class AptQuitMenuTest : public AptPlayerTest
{
protected:
	static void SetUpTestSuite()
	{
		AptPlayerTest::SetUpTestSuite();
		const char *folder = SDL_getenv("RTS_TEST_BFME");
		if (folder == NULL || folder[0] == 0)
			return;
		std::string path = folder;
		if (path.back() != '/' && path.back() != '\\')
			path += '/';
		s_hasGame = TheArchiveFileSystem->loadBigFilesFromDirectory(path.c_str(), "*.big");
		EXPECT_TRUE(s_hasGame) << path;
	}

	virtual void SetUp()
	{
		AptPlayerTest::SetUp();
		if (IsSkipped())
			return;
		if (!s_hasGame)
			GTEST_SKIP() << "RTS_TEST_BFME is not set";
		m_texts.texts = {
			{ "GUI:Menu", "Menu" }, { "APT:Pause", "Pause" }, { "APT:ResumeGame", "Resume Game" }, { "APT:Options", "Options" },
			{ "APT:SaveGame", "Save Game" }, { "APT:LoadGame", "Load Game" }, { "APT:Restart", "Restart" }, { "APT:ExitMission", "Exit Mission" },
			{ "APT:Yes", "Yes" }, { "APT:No", "No" }, { "APT:AreYouSureYouWantToExitMessage", "Are you sure that you want to exit?" },
		};
		// Here the game goes on, so that the test needs less of it.
		TheGameLogic->setGameMode(GAME_LAN);
		startPlayer();
		play(5);
	}
	virtual void TearDown()
	{
		AptQuitMenu::hide();
		AptPlayerTest::TearDown();
	}

	// Where the buttons of the movie are
	static void clickResume(void) { click(512, 505); }
	static void clickExit(void) { click(512, 446); }
	static void clickOptions(void) { click(512, 223); }

	static bool s_hasGame;
};

bool AptQuitMenuTest::s_hasGame = false;

TEST_F(AptQuitMenuTest, OpensAndCloses)
{
	EXPECT_EQ(draw("quitmenu_before").count(0, 0, WIDTH, HEIGHT), 0);
	AptQuitMenu::show();
	EXPECT_TRUE(AptQuitMenu::isVisible());
	play(60);
	EXPECT_GT(draw("quitmenu").count(0, 0, WIDTH, HEIGHT), 20000);

	AptQuitMenu::hide();
	EXPECT_FALSE(AptQuitMenu::isVisible());
	play(2);
	EXPECT_EQ(draw("quitmenu_after").count(0, 0, WIDTH, HEIGHT), 0);

	AptQuitMenu::show();
	play(60);
	EXPECT_GT(draw("quitmenu_again").count(0, 0, WIDTH, HEIGHT), 20000);
}

TEST_F(AptQuitMenuTest, ResumeClosesIt)
{
	AptQuitMenu::show();
	play(60);
	clickOptions();  // disabled
	play(60);
	EXPECT_TRUE(AptQuitMenu::isVisible());
	clickResume();
	play(60);
	EXPECT_FALSE(AptQuitMenu::isVisible());
	EXPECT_EQ(TheAptPlayer->GetLevelIndex("QuitMenu.apt"), (Int)AptPlayer::NO_LEVEL);
	EXPECT_EQ(draw("quitmenu_resumed").count(0, 0, WIDTH, HEIGHT), 0);
}

TEST_F(AptQuitMenuTest, AsksBeforeItExits)
{
	AptQuitMenu::show();
	play(60);
	int exits = 0;
	// The real one needs the rest of the game.
	TheAptPlayer->RemoveCommand("AptQuitMenu::ExitMission");
	TheAptPlayer->AddCommand("AptQuitMenu::ExitMission", [&exits](const AsciiString&) { ++exits; });
	clickExit();
	play(60);
	draw("quitmenu_exit");
	EXPECT_EQ(exits, 0);
	EXPECT_TRUE(AptQuitMenu::isVisible());
}

// The background of the menus, which the player shows itself. It is a model that the game has to draw.
TEST_F(AptQuitMenuTest, ShowsTheBackground)
{
	std::vector<std::string> models;
	IRegion2D area = {};
	TheAptPlayer->AddCustomRender("View3D", [&](const AsciiString&, const AsciiString& properties, const IRegion2D& region) {
		models.push_back(properties.str());
		area = region;
	});
	draw("background_before");
	EXPECT_TRUE(models.empty());

	TheAptPlayer->ShowBackground(FALSE);
	play(60);
	draw("background");
	ASSERT_EQ(models.size(), 1u);
	EXPECT_NE(models[0].find("_RenderObj=SFE_MenuBkgrnd"), std::string::npos) << models[0];
	EXPECT_GE(area.width(), WIDTH);
	EXPECT_GE(area.height(), HEIGHT);

	TheAptPlayer->HideBackground(TRUE);
	play(60);
	models.clear();
	draw("background_hidden");
	EXPECT_TRUE(models.empty());
	TheAptPlayer->RemoveCustomRender("View3D");
}

// All movies load and can be drawn. Nothing in the game answers them here.
TEST_F(AptQuitMenuTest, DrawsTheOtherMovies)
{
	FilenameList files;
	TheArchiveFileSystem->getFileListInDirectory("", "", "*.apt", files, FALSE);
	ASSERT_GT(files.size(), 0u);
	// These make the movies ask for what the game does not have yet.
	for (const char *name : { "NumOfPlayers", "DoTrace", "ShowSaveReplay", "ShowOnlineHomeMovies", "SaveLoadMode",
			"PalantirMinLOD", "OnlineShellStartScreen", "NumberFormatter" })
		TheAptPlayer->AddExternHandler(name, [](Int, AsciiString *value, Bool lvalue) { if (!lvalue) *value = "0"; });
	for (const AsciiString& file : files)
	{
		std::string movie = std::filesystem::path(file.str()).stem().string();
		SCOPED_TRACE(movie);
		if (TheAptPlayer->GetLevelIndex(file) != AptPlayer::NO_LEVEL)
			continue;
		Int level = TheAptPlayer->AddLevel(file);
		play(60);
		EXPECT_TRUE(TheAptPlayer->isLevelLoaded(level));
		draw(("movie_" + movie).c_str());
		TheAptPlayer->RemoveLevel(level);
		play(2);
	}
}

}  // namespace
