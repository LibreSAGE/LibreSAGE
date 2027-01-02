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
#include "GameClient/GUI/GUICallbacks/Apt/AptGuiFX.h"
#include "GameClient/GUI/GUICallbacks/Apt/AptMainMenu.h"
#include "GameClient/GUI/GUICallbacks/Apt/AptMessageBox.h"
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

	// As in the game, upper and lower case are the same.
	struct Less { bool operator()(const std::string& a, const std::string& b) const { return SDL_strcasecmp(a.c_str(), b.c_str()) < 0; } };
	typedef std::map<std::string, std::string, Less> Texts;
	Texts texts;

private:
	AsciiStringVec m_none;
};

struct Picture
{
	std::vector<unsigned> pixels;
	unsigned at(int x, int y) const { return pixels[y * WIDTH + x] & 0xFFFFFF; }
	// The pixels in the rectangle that are not black, or not of the background
	int count(int x0, int y0, int x1, int y1, unsigned background = 0) const
	{
		int count = 0;
		for (int y = y0; y < y1; ++y)
			for (int x = x0; x < x1; ++x)
				count += at(x, y) != background;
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

// The box of GuiFX.apt
TEST_F(AptQuitMenuTest, ShowsMessageBoxes)
{
	AptGuiFX::init();
	AptMessageBox::init();
	EXPECT_EQ(TheAptPlayer->GetLevelIndex("GuiFX.apt"), (Int)AptPlayer::TOP_LEVEL);

	// It waits until the movie is there.
	std::vector<int> buttons;
	auto onButton = [&](AptMessageBox::Button button) {
		buttons.push_back(button);
		if (buttons.size() == 1)
			AptMessageBox::Show(AptMessageBox::MBT_OK, UnicodeString(L"Second"), UnicodeString(L"The answer was yes."), [&](AptMessageBox::Button b) { buttons.push_back(b); });
	};
	AptMessageBox::Show(AptMessageBox::MBT_YES_NO, UnicodeString(L"First"), UnicodeString(L"Is this a question?"), onButton);
	EXPECT_TRUE(AptMessageBox::isVisible());
	play(60);
	Picture yesNo = draw("messagebox_yesno");
	EXPECT_GT(yesNo.count(0, 0, WIDTH, HEIGHT), 10000);

	click(427, 458);
	play(60);
	EXPECT_EQ(buttons, std::vector<int>({ AptMessageBox::BUTTON_YES }));
	EXPECT_TRUE(AptMessageBox::isVisible());
	EXPECT_NE(draw("messagebox_ok").pixels, yesNo.pixels);
	click(512, 458);
	click(512, 458);
	play(60);
	EXPECT_EQ(draw("messagebox_closed").count(0, 0, WIDTH, HEIGHT), 0);
	EXPECT_EQ(buttons, std::vector<int>({ AptMessageBox::BUTTON_YES, AptMessageBox::BUTTON_OK }));
	EXPECT_FALSE(AptMessageBox::isVisible());

	std::wstring longText;
	for (int i = 0; i < 60; ++i)
		longText += L"words ";
	AptMessageBox::Show(AptMessageBox::MBT_NON_INTERACTIVE, UnicodeString(L""), UnicodeString(longText.c_str()));
	play(60);
	Picture large = draw("messagebox_large");
	EXPECT_GT(large.count(0, 0, WIDTH, HEIGHT), 10000);
	// The box darkens the display. The text stays inside, only the shadow of the frame is wider.
	EXPECT_EQ(large.count(0, 0, 130, HEIGHT, large.at(0, 0)), 0);
	EXPECT_EQ(large.count(WIDTH - 130, 0, WIDTH, HEIGHT, large.at(0, 0)), 0);
	AptMessageBox::Hide();
	play(60);
	EXPECT_EQ(draw("messagebox_hidden").count(0, 0, WIDTH, HEIGHT), 0);

	AptMessageBox::Show(AptMessageBox::MBT_OK, UnicodeString(L""), UnicodeString(L"gone in a moment"), nullptr, 1);
	play(60);
	SDL_Delay(5);
	play(60);
	EXPECT_FALSE(AptMessageBox::isVisible());

	AptMessageBox::shutdown();
	AptGuiFX::shutdown();
}

TEST_F(AptQuitMenuTest, ShowsTooltips)
{
	AptGuiFX::init();
	play(5);
	EXPECT_EQ(draw("tooltip_none").count(0, 0, WIDTH, HEIGHT), 0);
	AptGuiFX::ShowToolTip(UnicodeString(L"A tooltip that is long enough for more than one line of the box"), "Arial", 12, FALSE, 0xFFFFFFFF);
	AptGuiFX::MoveToolTip(400, 300);
	play(60);
	Picture picture = draw("tooltip");
	EXPECT_GT(picture.count(400, 250, 700, 350), 500);
	EXPECT_EQ(picture.count(0, 0, 400, HEIGHT), 0);
	AptGuiFX::HideToolTip();
	play(60);
	EXPECT_EQ(draw("tooltip_hidden").count(0, 0, WIDTH, HEIGHT), 0);
	AptGuiFX::shutdown();
}

TEST_F(AptQuitMenuTest, ShowsTheMainMenu)
{
	AptMainMenu::show();
	play(90);
	Picture menu = draw("mainmenu");
	EXPECT_GT(menu.count(0, 0, WIDTH, HEIGHT), 20000);

	// A screen that does not exist leads back.
	TheAptPlayer->SetExtern("MainMenuLevel", "SoloPlayMenu");
	EXPECT_STREQ(TheAptPlayer->GetExtern("MainMenuLevel").str(), "SoloPlayMenu");
	EXPECT_STREQ(TheAptPlayer->GetExtern("MainMenuContinueCampaign").str(), "0");
	TheAptPlayer->OnCommand("AptMainMenu::Skirmish", "");
	EXPECT_STREQ(TheAptPlayer->GetExtern("MainMenuLevel").str(), "");
	play(90);
	EXPECT_GT(draw("mainmenu_again").count(0, 0, WIDTH, HEIGHT), 20000);

	EXPECT_STREQ(TheAptPlayer->GetExtern("BlinkBattleSchoolOff").str(), "0");
	TheAptPlayer->OnCommand("AptMainMenu::BattleSchool", "");
	EXPECT_STREQ(TheAptPlayer->GetExtern("BlinkBattleSchoolOff").str(), "1");

	AptMainMenu::hide();
	play(2);
	EXPECT_EQ(draw("mainmenu_hidden").count(0, 0, WIDTH, HEIGHT), 0);
}

// The functions that open the screens of movies that are empty without the game
struct Opening
{
	const char *movie;
	const char *picture;
	const char *function;
	std::vector<AsciiString> params;
	const char *move;  // puts it, with the same number, in the middle
};
const Opening OPENINGS[] = {
	{ "mainmenu", "", "ShowMainMenu", {} },
	{ "mainmenu", "_credits", "ShowCredits", {} },
	{ "options", "", "assignOpen", { "normal" } },
	{ "options", "_online", "assignOpen", { "online" } },
	{ "options", "_advanced", "assignOpen", { "advanced" } },
	{ "skirmish", "", "OpenDefault", {} },
	{ "skirmish", "_persona", "PopUpPersona", {} },
	{ "lanlobby", "", "StartLobby", {} },
	{ "lanlobby", "_host", "HostGame", {} },
	{ "lanlobby", "_join", "JoinGame", {} },
	{ "onlinecustommatch", "", "StartLobby", {} },
	{ "onlinecustommatch", "_create", "CreateGame", {} },
	{ "onlinecustommatch", "_host", "HostGame", {} },
	{ "guifx", "", "ShowMessageBox", { "YesNo", "0" } },
	{ "guifx", "_large", "ShowMessageBox", { "YesNo", "1" } },
	{ "guifx", "_status", "ShowStatusBox", {} },
	{ "guifx", "_transfer", "FileTransferPopUpOpen", {} },
	{ "guifx", "_end", "ShowEndGame", { "1" } },
	{ "livingworldui", "", "CreateRegionPopup", { "1", "4294934592", "4294967295" }, "MoveRegionPopup" },
	{ "livingworldui", "_conquered", "CreateRegionConqueredNotice", { "2", "RegionConqueredNoticeGood" }, "MoveRegionConqueredNotice" },
	{ "bannerui", "", "AddBanner", { "0", "Flag", "Glow" } },
	{ "background", "", "ShowFrontEndBackground", {} },
	{ "palantir", "_commands", "ShowCommandInterface", {} },
	{ "palantir", "_heroes", "ShowHeroSelectInterface", {} },
};

// The texts of the game: a list of labels, each with a text whose bits are inverted
FakeGameText::Texts readTexts()
{
	FakeGameText::Texts texts;
	File *file = TheFileSystem->openFile("lang\\english\\lotr.csf", File::READ | File::BINARY);
	if (file == NULL)
		return texts;
	std::vector<unsigned char> data(file->size());
	file->read(data.data(), (Int)data.size());
	file->close();
	size_t at = 24;
	auto number = [&]() { UnsignedInt value = 0; if (at + 4 <= data.size()) memcpy(&value, &data[at], 4); at += 4; return value; };
	while (at + 12 <= data.size() && number() == 'LBL ')
	{
		UnsignedInt count = number(), length = number();
		if (at + length > data.size())
			break;
		std::string label((const char *)&data[at], length), text;
		at += length;
		for (UnsignedInt i = 0; i < count && at + 8 <= data.size(); ++i)
		{
			bool hasWave = number() == 'STRW';
			UnsignedInt characters = number();
			for (UnsignedInt c = 0; c < characters && at + 2 <= data.size(); ++c, at += 2)
				if (i == 0)
					text += data[at + 1] == 0xFF ? (char)~data[at] : '?';
			if (hasWave)
				at += number();
		}
		texts[label] = text;
	}
	return texts;
}

// All movies load and can be drawn, and what they import and show is there. Nothing in the game answers
// them here.
TEST_F(AptQuitMenuTest, DrawsTheOtherMovies)
{
	FakeGameText::Texts texts = readTexts();
	if (!texts.empty())
		m_texts.texts = texts;
	FilenameList files;
	TheArchiveFileSystem->getFileListInDirectory("", "", "*.apt", files, FALSE);
	ASSERT_GT(files.size(), 0u);
	// These make the movies ask for what the game does not have yet.
	std::map<std::string, std::string> externs = {
		{ "NumOfPlayers", "4" }, { "ShowSaveReplay", "0" }, { "ShowOnlineHomeMovies", "0" }, { "SaveLoadMode", "Load" },
		{ "GameTypes", "CampaignSkirmish" }, { "PalantirMinLOD", "0" }, { "OnlineShellStartScreen", "0" }, { "NumberFormatter", "0" },
		{ "TotalCampaignScore", "1000" }, { "playerSideType", "good" }, { "MainMenuLevel", "" }, { "MainMenuContinueCampaign", "0" },
		{ "BlinkBattleSchoolOff", "1" }, { "InSkirmish", "0" }, { "ScreenType", "0" }, { "PlayerFaction", "0" },
	};
	for (const auto& entry : externs)
	{
		std::string name = entry.first;
		TheAptPlayer->AddExternHandler(name.c_str(), [&externs, name](Int, AsciiString *value, Bool lvalue) {
			if (lvalue)
				externs[name] = value->str();
			else
				*value = externs[name].c_str();
		});
	}
	std::map<std::string, int> controls;
	for (const char *name : { "View3D", "RenderImage", "ListBox", "ComboBox", "TextEntry", "CheckBox", "HorzSlider", "BinkMovie" })
		TheAptPlayer->AddCustomRender(name, [&controls, name](const AsciiString&, const AsciiString&, const IRegion2D&) { ++controls[name]; });

	for (const AsciiString& file : files)
	{
		std::string movie = std::filesystem::path(file.str()).stem().string();
		SCOPED_TRACE(movie);
		if (TheAptPlayer->GetLevelIndex(file) != AptPlayer::NO_LEVEL)
		{
			EXPECT_TRUE(TheAptPlayer->isLevelLoaded(TheAptPlayer->GetLevelIndex(file)));
			continue;
		}
		std::vector<const Opening *> openings;
		for (const Opening& opening : OPENINGS)
			if (movie == opening.movie)
				openings.push_back(&opening);
		if (openings.empty() || openings[0]->picture[0])
			openings.insert(openings.begin(), (const Opening *)NULL);

		// Each from the start, because most screens have to be closed before another one
		for (const Opening *opening : openings)
		{
			controls.clear();
			Int level = TheAptPlayer->AddLevel(file);
			play(60);
			EXPECT_TRUE(TheAptPlayer->isLevelLoaded(level));
			if (opening)
			{
				TheAptPlayer->CallFunction(level, opening->function, opening->params);
				if (opening->move)
					TheAptPlayer->CallFunction(level, opening->move, { opening->params[0], "512", "384" });
				play(90);
			}
			std::string name = movie + (opening ? opening->picture : "");
			Picture picture = draw(("movie_" + name).c_str());
			std::string list;
			for (const auto& control : controls)
				list += " " + control.first + "*" + std::to_string(control.second);
			printf("%-28s %7d pixels; controls that the game has to draw:%s\n", name.c_str(), picture.count(0, 0, WIDTH, HEIGHT), list.c_str());
			TheAptPlayer->RemoveLevel(level);
			play(2);
		}
	}
}

}  // namespace
