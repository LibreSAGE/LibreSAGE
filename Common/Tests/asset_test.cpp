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

// The loaders of maps (WorldHeightMap) and models (WW3DAssetManager). The maps are written here,
// byte by byte, because those of the games cannot be part of the repository. With RTS_TEST_GENERALS
// or RTS_TEST_ZEROHOUR set to the folder of the game (the one with the .big files), all of its maps
// and models are loaded.

#include <gtest/gtest.h>

#include <SDL3/SDL.h>

#include <cstring>
#include <iostream>
#include <map>
#include <string>
#include <vector>

#include "PreRTS.h"
#include "always.h"
#include "assetmgr.h"
#include "htree.h"
#include "ramfile.h"
#include "rendobj.h"
#include "wwmath.h"

#include "Common/File.h"
#include "Common/FileSystem.h"
#include "Common/GlobalData.h"
#include "Common/MapObject.h"
#include "Common/MapReaderWriterInfo.h"
#include "Common/NameKeyGenerator.h"
#include "Common/TerrainTypes.h"
#include "Common/ThingFactory.h"
#include "Common/WellKnownKeys.h"
#include "GameLogic/ScriptEngine.h"
#include "GameLogic/SidesList.h"
#include "SDL3Device/Common/SDL3BIGFileSystem.h"
#include "SDL3Device/Common/SDL3LocalFileSystem.h"
#include "W3DDevice/GameClient/WorldHeightMap.h"

namespace
{

#ifdef RTS_GAME_ZEROHOUR
const char *const GAME_DATA = "RTS_TEST_ZEROHOUR";
#else
const char *const GAME_DATA = "RTS_TEST_GENERALS";
#endif

// A map in memory.
class MemoryStream : public ChunkInputStream
{
public:
	MemoryStream(const std::string& data) : m_data(data), m_pos(0) {}
	virtual Int read(void *pData, Int numBytes)
	{
		size_t left = m_data.size() - m_pos;
		size_t count = (size_t)numBytes < left ? (size_t)numBytes : left;
		memcpy(pData, m_data.data() + m_pos, count);
		m_pos += count;
		return (Int)count;
	}
	virtual UnsignedInt tell(void) { return (UnsignedInt)m_pos; }
	virtual Bool absoluteSeek(UnsignedInt pos)
	{
		if (pos > m_data.size())
			return FALSE;
		m_pos = pos;
		return TRUE;
	}
	virtual Bool eof(void) { return m_pos == m_data.size(); }

private:
	std::string m_data;
	size_t m_pos;
};

// Writes the format of a map: a table of names, then the chunks, which refer to it by number.
// Everything is little endian.
class MapWriter
{
public:
	void u8(int value) { m_chunks += (char)value; }
	void u16(int value) { number(m_chunks, value, 2); }
	void u32(int value) { number(m_chunks, value, 4); }
	void f32(float value)
	{
		int bits;
		memcpy(&bits, &value, 4);
		u32(bits);
	}
	void text(const std::string& value)
	{
		u16((int)value.size());
		m_chunks += value;
	}
	void bytes(const std::string& value) { m_chunks += value; }
	void open(const char *name, int version)
	{
		u32(id(name));
		u16(version);
		u32(0);
		m_open.push_back(m_chunks.size());
	}
	void close(void)
	{
		std::string size;
		number(size, (int)(m_chunks.size() - m_open.back()), 4);
		m_chunks.replace(m_open.back() - 4, 4, size);
		m_open.pop_back();
	}
	// The key of an entry in a dictionary, with the type of its value.
	void key(const char *name, Dict::DataType type) { u32(id(name) << 8 | type); }

	std::string file(void) const
	{
		std::string out = "CkMp";
		number(out, (int)m_ids.size(), 4);
		for (std::map<std::string, int>::const_iterator it = m_ids.begin(); it != m_ids.end(); ++it) {
			out += (char)it->first.size();
			out += it->first;
			number(out, it->second, 4);
		}
		return out + m_chunks;
	}

private:
	static void number(std::string& out, int value, int size)
	{
		for (int i = 0; i < size; ++i)
			out += (char)((unsigned)value >> (8 * i) & 0xFF);
	}
	int id(const std::string& name)
	{
		std::map<std::string, int>::iterator it = m_ids.find(name);
		if (it != m_ids.end())
			return it->second;
		int number = (int)m_ids.size() + 1;
		m_ids[name] = number;
		return number;
	}

	std::string m_chunks;
	std::map<std::string, int> m_ids;
	std::vector<size_t> m_open;
};

int heightAt(int x, int y) { return (x * 7 + y * 13) & 0xFF; }

void writeHeights(MapWriter& map, int width, int height, int border)
{
	map.open("HeightMapData", K_HEIGHT_MAP_VERSION_4);
	map.u32(width);
	map.u32(height);
	map.u32(border);
	map.u32(1);  // one boundary
	map.u32(width - 2 * border);
	map.u32(height - 2 * border);
	map.u32(width * height);
	for (int y = 0; y < height; ++y)
		for (int x = 0; x < width; ++x)
			map.u8(heightAt(x, y));
	map.close();
}

// flagBytes: the impassable flags, a bit for each cell. Not in versions before 7.
void writeTiles(MapWriter& map, int width, int height, int version, const std::string& flagBytes)
{
	std::string none(width * height * 2, '\0');
	map.open("BlendTileData", version);
	map.u32(width * height);
	for (int cell = 0; cell < width * height; ++cell)
		map.u16(cell & 0xFF);
	map.bytes(none);  // blends
	map.bytes(none);  // second blends
	map.bytes(none);  // cliffs
	map.bytes(flagBytes);
	map.u32(256);  // tiles
	map.u32(1);  // blends: only the one that is always there
	map.u32(1);  // cliffs, too
	map.u32(1);  // one texture, that the game does not know
	map.u32(0);
	map.u32(256);
	map.u32(16);
	map.u32(0);
	map.text("TestTerrain");
	map.u32(0);  // edges
	map.u32(0);
	map.close();
}

class AssetTest : public ::testing::Test
{
protected:
	virtual void SetUp()
	{
		TheFileSystem = new FileSystem;
		TheLocalFileSystem = new SDL3LocalFileSystem;
		TheArchiveFileSystem = new SDL3BIGFileSystem;
		TheNameKeyGenerator = new NameKeyGenerator;
		TheNameKeyGenerator->init();
		TheWritableGlobalData = new GlobalData;
		TheTerrainTypes = new TerrainTypeCollection;
		TheThingFactory = new ThingFactory;
		TheSidesList = new SidesList;
		TheScriptEngine = new ScriptEngine;  // for the scripts of the players
		TheScriptEngine->init();
	}
	virtual void TearDown()
	{
		WorldHeightMap::freeListOfMapObjects();
		delete TheScriptEngine;
		TheScriptEngine = NULL;
		delete TheSidesList;
		TheSidesList = NULL;
		delete TheThingFactory;
		TheThingFactory = NULL;
		delete TheTerrainTypes;
		TheTerrainTypes = NULL;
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

	// Opens the .big files of the game. False if the folder is not set.
	static bool openGameData(void)
	{
		const char *folder = SDL_getenv(GAME_DATA);
		if (folder == NULL || folder[0] == 0)
			return false;
		std::string path = folder;
		if (path[path.size() - 1] != '/' && path[path.size() - 1] != '\\')
			path += '/';
		EXPECT_TRUE(TheArchiveFileSystem->loadBigFilesFromDirectory(path.c_str(), "*.big")) << path;
		return true;
	}

	static FilenameList filesOfTheGame(const char *folder, const char *mask)
	{
		FilenameList files;
		TheFileSystem->getFileListInDirectory(folder, mask, files, TRUE);
		return files;
	}
};

class MapTest : public AssetTest
{
};

class ModelTest : public AssetTest
{
protected:
	virtual void SetUp()
	{
		AssetTest::SetUp();
		WWMath::Init();
		m_assets = new WW3DAssetManager;
	}
	virtual void TearDown()
	{
		m_assets->Free_Assets();
		delete m_assets;
		WWMath::Shutdown();
		AssetTest::TearDown();
	}

	bool load(void *data, size_t size)
	{
		RAMFileClass file(data, (int)size);
		return m_assets->Load_3D_Assets(file);
	}
	// A model of the repository.
	bool load(const char *path)
	{
		size_t size = 0;
		void *data = SDL_LoadFile((std::string(RTS_SOURCE_DIR "/") + path).c_str(), &size);
		bool loaded = data != NULL && load(data, size);
		SDL_free(data);
		return loaded;
	}

	WW3DAssetManager *m_assets;
};

}  // namespace

TEST_F(MapTest, ReadsTheHeights)
{
	MapWriter map;
	writeHeights(map, 40, 30, 5);
	writeTiles(map, 40, 30, K_BLEND_TILE_VERSION_6, "");
	MemoryStream stream(map.file());

	WorldHeightMap *heightMap = new WorldHeightMap(&stream);
	EXPECT_EQ(heightMap->getXExtent(), 40);
	EXPECT_EQ(heightMap->getYExtent(), 30);
	EXPECT_EQ(heightMap->getBorderSize(), 5);
	for (int y = 0; y < 30; ++y)
		for (int x = 0; x < 40; ++x)
			ASSERT_EQ(heightMap->getHeight(x, y), heightAt(x, y)) << x << ", " << y;
	ASSERT_EQ(heightMap->getAllBoundaries().size(), 1u);
	EXPECT_EQ(heightMap->getAllBoundaries()[0].x, 30);
	EXPECT_EQ(heightMap->getAllBoundaries()[0].y, 20);
	heightMap->Release_Ref();
}

// Version 8 has a bit for each cell, in rows of whole bytes.
TEST_F(MapTest, ReadsTheImpassableCells)
{
	const int widths[] = { 32, 33, 38, 39, 40 };
	for (size_t i = 0; i < sizeof(widths) / sizeof(widths[0]); ++i) {
		const int width = widths[i], height = 12;
		const int rowBytes = (width + 7) / 8;
		std::string flags(rowBytes * height, '\0');
		for (int y = 0; y < height; ++y)
			for (int x = 0; x < width; ++x)
				if ((x + 2 * y) % 5 == 0)
					flags[y * rowBytes + x / 8] |= 1 << (x & 7);

		MapWriter map;
		writeHeights(map, width, height, 0);
		writeTiles(map, width, height, K_BLEND_TILE_VERSION_8, flags);
		MemoryStream stream(map.file());

		WorldHeightMap *heightMap = new WorldHeightMap(&stream);
		// Generals has shorter rows in memory, see below. The first cells are right in both games.
		const int checked = WorldHeightMap::getFlagBytesPerRow(width) * 8;
		for (int y = 0; y < height; ++y)
			for (int x = 0; x < width && x < checked; ++x)
				ASSERT_EQ(heightMap->getCliffState(x, y) != 0, (x + 2 * y) % 5 == 0) << "width " << width << ": " << x << ", " << y;
#ifdef RTS_GAME_ZEROHOUR
		EXPECT_GE(checked, width);
#endif
		heightMap->Release_Ref();
	}
}

// In version 7 the rows were too short for most widths. The original Generals also reads the last
// cells of a row from the next one. The pathfinder uses these flags, so replays depend on it.
TEST_F(MapTest, ReadsTheShortRowsOfVersion7)
{
	const int width = 38, height = 12;
	const int rowBytes = (width + 1) / 8;
	ASSERT_EQ(rowBytes, 4);  // 32 of 38 cells
	std::string flags(rowBytes * height, '\0');
	flags[3 * rowBytes] = 1 << 2;  // cell 2 of row 3

	MapWriter map;
	writeHeights(map, width, height, 0);
	writeTiles(map, width, height, K_BLEND_TILE_VERSION_7, flags);
	MemoryStream stream(map.file());

	WorldHeightMap *heightMap = new WorldHeightMap(&stream);
	for (int y = 0; y < height - 1; ++y) {
		for (int x = 0; x < width; ++x) {
			bool expected = x == 2 && y == 3;
#ifdef RTS_GAME_GENERALS
			expected = expected || (x == 34 && y == 2);
#endif
			ASSERT_EQ(heightMap->getCliffState(x, y) != 0, expected) << x << ", " << y;
		}
	}
	heightMap->Release_Ref();
}

#ifndef _DEBUG  // where a reference count asserts on the half loaded map
TEST_F(MapTest, RefusesAMapWithTheWrongSize)
{
	MapWriter map;
	map.open("HeightMapData", K_HEIGHT_MAP_VERSION_3);
	map.u32(10);
	map.u32(10);
	map.u32(0);
	map.u32(50);  // and not 100
	map.bytes(std::string(50, '\0'));
	map.close();
	MemoryStream stream(map.file());
	EXPECT_ANY_THROW(new WorldHeightMap(&stream));
}
#endif

// What the game logic reads: the world and its objects.
TEST_F(MapTest, ReadsTheObjects)
{
	MapWriter map;
	writeHeights(map, 20, 20, 0);
	map.open("WorldInfo", K_WORLDDICT_VERSION_1);
	map.u16(1);
	map.key("mapName", Dict::DICT_ASCIISTRING);
	map.text("A test");
	map.close();
	map.open("ObjectsList", K_OBJECTS_VERSION_3);
	map.open("Object", K_OBJECTS_VERSION_3);
	map.f32(12.5f);
	map.f32(34.0f);
	map.f32(0.0f);
	map.f32(1.5f);
	map.u32(0);
	map.text("TestTank");
	map.u16(2);
	map.key("objectInitialHealth", Dict::DICT_INT);
	map.u32(75);
	map.key("objectEnabled", Dict::DICT_BOOL);
	map.u8(1);
	map.close();
	map.open("Object", K_OBJECTS_VERSION_3);
	map.f32(1.0f);
	map.f32(2.0f);
	map.f32(0.0f);
	map.f32(0.0f);
	map.u32(0);
	map.text("*Waypoints/Waypoint");
	map.u16(2);
	map.key("waypointID", Dict::DICT_INT);
	map.u32(7);
	map.key("waypointName", Dict::DICT_ASCIISTRING);
	map.text("Start");
	map.close();
	map.close();
	MemoryStream stream(map.file());

	WorldHeightMap *heightMap = new WorldHeightMap(&stream, TRUE);
	EXPECT_STREQ(MapObject::getWorldDict()->getAsciiString(TheKey_mapName).str(), "A test");

	MapObject *tank = MapObject::getFirstMapObject();
	ASSERT_TRUE(tank != NULL);
	EXPECT_STREQ(tank->getName().str(), "TestTank");
	EXPECT_EQ(tank->getLocation()->x, 12.5f);
	EXPECT_EQ(tank->getLocation()->y, 34.0f);
	EXPECT_EQ(tank->getAngle(), 1.5f);
	EXPECT_EQ(tank->getProperties()->getInt(TheKey_objectInitialHealth), 75);
	EXPECT_TRUE(tank->getProperties()->getBool(TheKey_objectEnabled));
	EXPECT_FALSE(tank->isWaypoint());

	MapObject *waypoint = tank->getNext();
	ASSERT_TRUE(waypoint != NULL);
	EXPECT_TRUE(waypoint->isWaypoint());
	EXPECT_EQ(waypoint->getWaypointID(), 7);
	EXPECT_STREQ(waypoint->getWaypointName().str(), "Start");
	EXPECT_TRUE(waypoint->getNext() == NULL);
	heightMap->Release_Ref();
}

TEST_F(MapTest, LoadsTheMapsOfTheGame)
{
	if (!openGameData())
		GTEST_SKIP() << GAME_DATA << " is not set";

	FilenameList files = filesOfTheGame("maps\\", "*.map");
	ASSERT_GT(files.size(), 0u);
	std::cout << "[          ] " << files.size() << " maps" << std::endl;
	int objects = 0;
	for (FilenameList::const_iterator it = files.begin(); it != files.end(); ++it) {
		SCOPED_TRACE(it->str());
		for (int logicOnly = 0; logicOnly < 2; ++logicOnly) {
			CachedFileInputStream stream;
			ASSERT_TRUE(stream.open(*it));
			WorldHeightMap *heightMap = NULL;
			ASSERT_NO_THROW(heightMap = new WorldHeightMap(&stream, logicOnly != 0));
			EXPECT_GT(heightMap->getXExtent(), 0);
			EXPECT_GT(heightMap->getYExtent(), 0);
			EXPECT_GE(heightMap->getBorderSize(), 0);
			if (logicOnly) {
				for (MapObject *object = MapObject::getFirstMapObject(); object != NULL; object = object->getNext())
					++objects;
			}
			heightMap->Release_Ref();
		}
	}
	// Not in each map: CHI08 of Generals has none.
	EXPECT_GT(objects, 0);
}

TEST_F(ModelTest, LoadsAMesh)
{
	ASSERT_TRUE(load("Common/Tools/W3DView/Res/Light.w3d"));
	RenderObjClass *light = m_assets->Create_Render_Obj("LIGHT");
	ASSERT_TRUE(light != NULL);
	EXPECT_EQ(light->Class_ID(), RenderObjClass::CLASSID_MESH);
	EXPECT_GT(light->Get_Num_Polys(), 0);
	SphereClass sphere;
	light->Get_Obj_Space_Bounding_Sphere(sphere);
	EXPECT_GT(sphere.Radius, 0.0f);
	light->Release_Ref();
}

TEST_F(ModelTest, LoadsAHierarchy)
{
	ASSERT_TRUE(load("Common/Libraries/Source/WWVegas/WW3D2/RequiredAssets/ShatterPlanes0.w3d"));
	HTreeClass *tree = m_assets->Get_HTree("SHATTERPLANES0");
	ASSERT_TRUE(tree != NULL);
	EXPECT_EQ(tree->Num_Pivots(), 22);
	EXPECT_EQ(tree->Get_Bone_Index("ROOTTRANSFORM"), 0);
	EXPECT_GT(tree->Get_Bone_Index("PLANE17"), 0);
}

TEST_F(ModelTest, DoesNotKnowOtherModels)
{
	ASSERT_TRUE(load("Common/Tools/W3DView/Res/Light.w3d"));
	EXPECT_FALSE(m_assets->Render_Obj_Exists("TANK"));
	EXPECT_TRUE(m_assets->Get_HTree("LIGHT") == NULL);
}

TEST_F(ModelTest, LoadsTheModelsOfTheGame)
{
	if (!openGameData())
		GTEST_SKIP() << GAME_DATA << " is not set";

	FilenameList files = filesOfTheGame("Art\\W3D\\", "*.w3d");
	ASSERT_GT(files.size(), 0u);
	std::cout << "[          ] " << files.size() << " models" << std::endl;
	for (FilenameList::const_iterator it = files.begin(); it != files.end(); ++it) {
		SCOPED_TRACE(it->str());
		File *file = TheFileSystem->openFile(it->str(), File::READ | File::BINARY);
		ASSERT_TRUE(file != NULL);
		std::vector<char> data(file->size());
		if (!data.empty()) {
			ASSERT_EQ(file->read(&data[0], (Int)data.size()), (Int)data.size());
			EXPECT_TRUE(load(&data[0], data.size()));
		}
		file->close();
	}

	// Every mesh has a size.
	RenderObjIterator *models = m_assets->Create_Render_Obj_Iterator();
	int meshes = 0;
	for (models->First(); !models->Is_Done(); models->Next()) {
		if (models->Current_Item_Class_ID() != RenderObjClass::CLASSID_MESH)
			continue;
		RenderObjClass *mesh = m_assets->Create_Render_Obj(models->Current_Item_Name());
		ASSERT_TRUE(mesh != NULL) << models->Current_Item_Name();
		EXPECT_GT(mesh->Get_Num_Polys(), 0) << models->Current_Item_Name();
		mesh->Release_Ref();
		++meshes;
	}
	m_assets->Release_Render_Obj_Iterator(models);
	EXPECT_GT(meshes, 0);
}
