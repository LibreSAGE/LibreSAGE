# MAP file format

A `.map` file is what WorldBuilder saves: terrain, objects, players, scripts and lighting of one map. The same format is used for `.bse` files (bases, BFME and later) and `.scb` files (scripts exported from WorldBuilder).

This document covers the container, every chunk with its versions, and which game added what. "BFME" is The Battle for Middle-earth, "ROTWK" is The Rise of the Witch-king.

- [How the history was determined](#how-the-history-was-determined)
- [Container](#container)
- [What each game added](#what-each-game-added)
- [Chunk versions per game](#chunk-versions-per-game)
- [Terrain chunks](#terrain-chunks)
- [Object chunks](#object-chunks)
- [Player and script chunks](#player-and-script-chunks)
- [Area and water chunks](#area-and-water-chunks)
- [Lighting and environment chunks](#lighting-and-environment-chunks)
- [Camera chunks](#camera-chunks)
- [Chunks of `.scb` files](#chunks-of-scb-files)
- [Chunks that do not ship](#chunks-that-do-not-ship)
- [Support in this repository](#support-in-this-repository)

## How the history was determined

- **Generals and Zero Hour:** the source code in this repository. Versions older than the released maps are known only from the readers and the comments in [MapReaderWriterInfo.h](../Common/GameEngine/Include/Common/MapReaderWriterInfo.h).
- **BFME, BFME II, ROTWK:** every map, base and script file in the `.big` archives of an installed copy. No source code was released for these games. Many field names follow [OpenSAGE](https://github.com/OpenSAGE/OpenSAGE).

| | Generals | Zero Hour | BFME | BFME II | ROTWK |
|---|---|---|---|---|---|
| Files examined | 55 | 116 | 221 | 271 | 175 |

The layouts below were checked against all 838 files: each chunk ends exactly where its layout says. This confirms sizes and types, not the meaning of every field.

The BFME II archives also contain maps and bases that were last saved during the development of BFME or early in that of BFME II. Its columns therefore show old versions and intermediate steps next to the final ones.

## Container

All values are little-endian. The code is in [DataChunk.cpp](../Common/GameEngine/Source/Common/System/DataChunk.cpp).

### Compression

Most files are compressed as a whole:

| Type | Field |
|---|---|
| `char[4]` | `EAR\0` for RefPack, `ZL1\0` to `ZL9\0` for zlib |
| `int32` | Uncompressed size |
| | Compressed data |

A file that starts with `CkMp` is not compressed. Of the 55 Generals maps, 50 use RefPack, one zlib (`ZL5`) and four no compression. All maps and bases of the later games use RefPack; the `.scb` files are uncompressed.

### Name table

| Type | Field |
|---|---|
| `char[4]` | `CkMp` |
| `int32` | Number of names |
| | Per name: `uint8` length, the characters, `uint32` ID |

The table holds the names of the chunks and the dictionary keys, and since Zero Hour the names of script actions and conditions. Everywhere else in the file, a name is only its ID. IDs differ from file to file.

Compare names without regard to case: two BFME files contain `PolyGonTriggers`, and some BFME objects have `ObjectName` instead of `objectName`.

### Chunks

After the table, chunks follow to the end of the file:

| Type | Field |
|---|---|
| `uint32` | ID of the chunk's name |
| `uint16` | Version |
| `int32` | Size of the content, without this header |
| | Content |

**Each chunk has its own version**; the file has none. Nothing marks a chunk that contains other chunks: they can follow its own fields, and only code that knows the parent can find them. A reader skips chunks it does not know.

### Basic types

| Name here | Layout |
|---|---|
| `bool` | `uint8` |
| `string` | `uint16` length, then 8-bit characters, no terminating zero |
| `wstring` | `uint16` length in characters, then UTF-16 |
| `namekey` | `uint32`: ID in the name table `<< 8`, plus the type byte 3 |
| `dict` | `uint16` number of entries, then per entry a `uint32` key (ID `<< 8`, plus type) and the value |

| `dict` type | Value |
|---|---|
| 0 | `bool` |
| 1 | `int32` |
| 2 | `float32` |
| 3 | `string` |
| 4 | `wstring` |

Dictionaries are the reason why objects, players and teams could get new properties without a new chunk version.

## What each game added

### Generals

The base format: `HeightMapData`, `BlendTileData`, `WorldInfo`, `SidesList` with players, teams and scripts, `ObjectsList`, `PolygonTriggers`, `GlobalLighting` and `WaypointsList`.

### Zero Hour

No new chunks, but new versions:

- `BlendTileData` 8: fixes the row length of the impassable flags.
- `PolygonTriggers` 4: the WorldBuilder layer of each area.
- `Condition` 4 and `ScriptAction` 2: the internal name next to the number, so that scripts survive a change in the order of the enum.
- `PlayerScriptsList` 5 and `ScriptsPlayers` 2 (optional player dictionaries in `.scb` files).
- New object properties: ambient sound (`objectSoundAmbient*`), `objectVisualRange` and `objectShroudClearingDistance`.

### BFME

- Heights with 16 bits (`HeightMapData` 5).
- More flags per cell, and 32-bit blend indices (`BlendTileData` 10 to 15).
- `SidesList` split up: `Teams`, `PlayerScriptsList` and `BuildLists` are now top-level chunks.
- New chunks: `MPPositionList`, `LibraryMapLists`, `CastleTemplates`, `EnvironmentData`, `NamedCameras` and `SkyboxSettings`.
- Water settings per area (`PolygonTriggers` 5), separate lights for infantry (`GlobalLighting` 7), nested script groups (`ScriptGroup` 3).
- Camera limits and `mapDescription` in `WorldInfo`.

### BFME II

- `PolygonTriggers` replaced by `TriggerAreas`, `StandingWaterAreas`, `RiverAreas` and `StandingWaveAreas`.
- New chunks: `PostEffectsChunk` and `CameraAnimationList`.
- Flammability and visibility per cell (`BlendTileData` 16 and 17).
- Scripts: actions that run one after the other (`Script` 3), actions and conditions that can be disabled, inverted conditions (`ScriptAction` 3, `Condition` 5).
- Build priority and phase for the parts of a base (`CastleTemplates` 4).
- `SkyboxSettings` dropped during development.
- New object properties, among them `objectExperienceLevel`, `objectInitialStance`, `objectUpgradesList` and `GenericAIObject*`.

### ROTWK

No new chunks, versions or object properties in maps and bases. It uses the final version of each BFME II chunk throughout, so its files are the best reference for that format.

## Chunk versions per game

Versions found in the files, with the number of files if there are several. "-" means that the chunk does not occur. The order is that of the chunks in a file.

| Chunk | Generals | Zero Hour | BFME | BFME II | ROTWK |
|---|---|---|---|---|---|
| `HeightMapData` | 4 | 4 | 5 | 5 | 5 |
| `BlendTileData` | 6 (3), 7 (52) | 8 | 8-11 (25), 14 (5), 15 (191) | 8-15 (120), 16 (12), 17 (13), 18 (126) | 18 |
| `WorldInfo` | 1 | 1 | 1 | 1 | 1 |
| `MPPositionList` | - | - | 0 | 0 | 0 |
| `SidesList` | 3 | 3 | 5 (6), 6 (215) | 5 (4), 6 (267) | 6 |
| `LibraryMapLists` | - | - | 1 | 1 | 1 |
| `Teams` | in `SidesList` | in `SidesList` | 1 | 1 | 1 |
| `PlayerScriptsList` | 3 (1), 4 (54), in `SidesList` | 5, in `SidesList` | 5 | 5 (64), 6 (83), 1 (124) | 1 |
| `BuildLists` | in `SidesList` | in `SidesList` | 1 | 1 | 1 |
| `ObjectsList` | 3 | 3 | 3 | 3 | 3 |
| `PolygonTriggers` | 3 | 4 | 4 (4), 5 (217) | 4 (3), 5 (65) | - |
| `TriggerAreas` | - | - | - | 1 | 1 |
| `StandingWaterAreas` | - | - | - | 2 | 2 |
| `RiverAreas` | - | - | - | 1 (88), 2 (115) | 2 |
| `StandingWaveAreas` | - | - | - | 1 (13), 2 (138) | 2 |
| `GlobalLighting` | 3 | 3 | 7 | 7 (157), 8 (114) | 8 |
| `PostEffectsChunk` | - | - | - | 1 | 1 |
| `EnvironmentData` | - | - | 2 (4), 3 (217) | 2 (3), 3 (268) | 3 |
| `NamedCameras` | - | - | 2 | 2 | 2 |
| `CameraAnimationList` | - | - | - | 1 (8), 3 (143) | 3 |
| `CastleTemplates` | - | - | 1 (3), 2 (60) | 1-4 (83), 5 (67) | 5 |
| `WaypointsList` | 1 | 1 | 1 | 1 | 1 |
| `SkyboxSettings` | - | - | 1 | 1 (133) | - |

Chunks inside the script lists:

| Chunk | Generals | Zero Hour | BFME | BFME II | ROTWK |
|---|---|---|---|---|---|
| `ScriptList` | 1 | 1 | 1 | 1 | 1 |
| `ScriptGroup` | 2 | 2 | 2, 3 | 2, 3 | 3 |
| `Script` | 1, 2 | 2 | 2 | 2, 3, 4 | 4 |
| `OrCondition` | 1 | 1 | 1 | 1 | 1 |
| `Condition` | 2, 3 | 4 | 4 | 4, 5, 6 | 6 |
| `ScriptAction`, `ScriptActionFalse` | 1 | 2 | 2 | 2, 3 | 3 |

In BFME II, the version of `PlayerScriptsList` starts again at 1, so a higher number does not mean a newer file. The chunk has no fields of its own; what matters are the versions of the chunks inside.

## Terrain chunks

### `HeightMapData`

The height grid. `BlendTileData` needs its size, so it comes first.

| Type | Field | Since version |
|---|---|---|
| `int32` | Width, in height samples | 1 |
| `int32` | Height, in height samples | 1 |
| `int32` | Width of the border that is not playable, in cells | 3 |
| `int32` | Number of boundaries | 4 |
| `int32[2]` | Per boundary: upper right corner of a playable area. The lower left corner is always (0, 0) | 4 |
| `int32` | Number of samples, width * height | 1 |
| `uint8[]` or `uint16[]` | The samples, row by row: 8 bits up to version 4, 16 bits since version 5 | 1 |

| Version | Change | Game |
|---|---|---|
| 1 | Cell size 5.0. The reader keeps every second sample | before release |
| 2 | Cell size 10.0 | before release |
| 3 | Border | before release |
| 4 | Several boundaries | Generals |
| 5 | 16-bit samples | BFME |

One step is 0.625 units with 8 bits (`MAP_HEIGHT_SCALE`) and, according to OpenSAGE, 0.0390625 (1/16 of that) with 16 bits.

### `BlendTileData`

Textures of the terrain and flags for each cell. "Cells" is width * height of `HeightMapData`. A "bit field" has one bit per cell, lowest bit first, with each row padded to whole bytes: `(width + 7) / 8` bytes per row.

| Type | Field | Versions |
|---|---|---|
| `int32` | Number of cells | all |
| `int16[cells]` | Texture tile of the cell | all |
| *index*`[cells]` | Blend, 0 for none | all |
| *index*`[cells]` | Second blend, for three textures in a cell | 6+ |
| *index*`[cells]` | Cliff mapping, 0 for none | 5+ |
| bit field | Impassable | 7+ |
| bit field | Impassable to players | 10+ |
| bit field | Narrow passage | 11+ |
| bit field | Taintable | 14+ |
| bit field | Extra passable | 15+ |
| `uint8[cells]` | Flammability | 16+ |
| bit field | Visible | 17+ |
| `int32` | Number of texture tiles | all |
| `int32` | Number of blends + 1 | all |
| `int32` | Number of cliff mappings + 1 | 5+ |
| `int32` | Number of textures | all |
| | Per texture: `int32` first tile, `int32` number of tiles, `int32` width in tiles, `int32` unused, `string` name of the terrain | all |
| `int32`, `int32` | Number of edge tiles, number of edge textures | 4+ |
| | Per edge texture: like a texture, without the unused field | 4+ |
| | The blends, see below | all |
| | Cliff mappings: `int32` tile, `float32[8]` four UV pairs, `bool` flip, `bool` mutant | 5+ |

*index* is `int16`, but `int32` in versions 14 to 18.

A blend:

| Type | Field | Versions |
|---|---|---|
| `int32` | Tile that is blended in | all |
| `uint8[5]` | Horizontal, vertical, right diagonal, left diagonal, inverted | all |
| `uint8` | Long diagonal | 3+ |
| `int32` | Edge texture, -1 for none | 4+ |
| `int32` | Always 0x7ADA0000 | all |

| Version | Change | Game |
|---|---|---|
| 1, 2 | Cell size 5.0, then 10.0 | before release |
| 3 | Long diagonal blends | before release |
| 4 | Custom blend edges | before release |
| 5 | UV coordinates for cliffs | before release |
| 6 | Second blend layer | Generals |
| 7 | Impassable flags, with a bug: only `(width + 1) / 8` bytes per row | Generals |
| 8 | Impassable flags with the right row length | Zero Hour |
| 9 | Same layout as 8 | BFME |
| 10, 11 | Impassable to players; narrow passage | BFME |
| 14 | Taintable, 32-bit indices | BFME |
| 15 | Extra passable | BFME |
| 16, 17 | Flammability; visible | BFME II |
| 18 | Same layout as 17 | BFME II |

Versions 12 and 13 do not occur in any file.

## Object chunks

### `WorldInfo`

One `dict` with properties of the map.

| Key | Type | First found in |
|---|---|---|
| `weather` | `int32` | Generals |
| `mapName` | `string` | Generals |
| `compression` | `int32` | Generals |
| `mapDescription` | `string` | BFME |
| `isScenarioMultiplayer` | `bool` | BFME |
| `cameraGroundMinHeight`, `cameraGroundMaxHeight`, `cameraMinHeight`, `cameraMaxHeight`, `cameraPitchAngle`, `cameraYawAngle`, `cameraScrollSpeedScalar`, `cameraMapHeightSmoothnessScalar` | `float32` | BFME |
| `isLivingWorldScriptHolder` | `bool` | BFME II |

### `ObjectsList`

Contains only `Object` chunks. Waypoints, roads, bridges, scorch marks and lights are objects as well.

`Object`:

| Type | Field | Since version |
|---|---|---|
| `float32[3]` | Position. Up to version 2, the reader sets Z to 0 | 1 |
| `float32` | Angle | 1 |
| `int32` | Flags | 1 |
| `string` | Name of the object template | 1 |
| `dict` | Properties: `originalOwner`, `uniqueID`, `objectInitialHealth`, `waypointID`, ... | 2 |

Released maps contain only version 3. All games use the same flags (`FLAG_*` in `MapObject.h`): 0x1 drawn in the water mirror, 0x2 and 0x4 start and end of a road, 0x8 angled corner, 0x10 and 0x20 start and end of a bridge, 0x40 tight corner, 0x80 road join, 0x100 not rendered.

New properties per game (first found in its files):

| Game | Properties |
|---|---|
| Zero Hour | `objectSoundAmbient`, `objectSoundAmbientCustomized`, `...Enabled`, `...Looping`, `...LoopCount`, `...MinVolume`, `...Volume`, `...MinRange`, `...MaxRange`, `...Priority`, `objectVisualRange`, `objectShroudClearingDistance` |
| BFME | `alignToTerrain`, `objectBaseName`, `objectIsABase`, `objectEventsList`, `objectPrototypeScale`, `waypointType`, `waypointTypeOption` |
| BFME II | `objectBasePhase`, `objectBasePriority`, `objectExperienceLevel`, `objectInitialStance`, `objectUpgradesList`, `GenericAIObjectID`, `GenericAIObjectName`, `GenericAIObjectType`, `GenericAIObjectWallHubNumber` |

### `WaypointsList`

The connections between waypoints: `int32` count, then per connection two `int32` waypoint IDs. The waypoints themselves are objects.

### `CastleTemplates` (BFME)

The parts of a base. Occurs in `.bse` files.

| Type | Field | Since version |
|---|---|---|
| `namekey` | Name of the base, e.g. `Camp_Gondor` | 1 |
| `uint32` | Number of parts | 1 |
| | Per part: `string` name, `string` object template, `float32[3]` offset, `float32` angle | 1 |
| | Also per part: `uint32` priority, `uint32` phase | 4 |
| `uint32` | 1 if there is a perimeter, otherwise 0 | 2 |
| `uint32` | Number of points (only with a perimeter) | 2 |
| | Per point: `int32[3]` in version 2, `float32[2]` since version 3 | 2 |

BFME uses versions 1 and 2, BFME II added 3 to 5. Version 5 has the layout of 4.

## Player and script chunks

Generals and Zero Hour keep everything in `SidesList`. BFME moved the parts to the top level:

```text
Generals, Zero Hour              BFME and later

SidesList                        SidesList
  players, build lists             players, build lists
  teams                          Teams
  PlayerScriptsList              PlayerScriptsList
                                 BuildLists
```

### `SidesList`

| Type | Field | Versions |
|---|---|---|
| `bool` | Unknown | 6+ |
| `int32` | Number of players | all |
| | Per player: `dict` (`playerName`, `playerFaction`, `playerAllies`, ...), `int32` length of the build list, the build list | all |
| `int32` | Number of teams | 2 to 4 |
| `dict[]` | The teams | 2 to 4 |
| chunk | `PlayerScriptsList` | up to 4 |

An entry of a build list:

| Type | Field | Since version |
|---|---|---|
| `string` | Name of the building | 1 |
| `string` | Object template | 1 |
| `float32[3]` | Position. The reader sets Z to 0 | 1 |
| `float32` | Angle | 1 |
| `bool` | Built at the start | 1 |
| `int32` | Number of rebuilds | 1 |
| `string` | Script | 3 |
| `int32` | Health | 3 |
| `bool[3]` | Whiner, unsellable, repairable | 3 |

Released files have version 3 (Generals, Zero Hour), 5 and 6 (BFME and later).

### `Teams` (BFME)

`int32` count, then one `dict` per team. The properties are those from the old `SidesList`. BFME II added, among others, experience levels and upgrades for the units of a team.

### `BuildLists` (BFME)

`int32` count. Per list a `namekey` with the faction, an `int32` length, and entries as in `SidesList` version 3.

### `MPPositionList` (BFME)

Contains one `MPPositionInfo` chunk per start position:

| Type | Field | Since version |
|---|---|---|
| `bool` | Open to human players | 0 |
| `bool` | Open to computer players | 0 |
| `bool` | Load the AI script | 1 |
| `uint32` | Team | 0 |
| `uint32`, `string[]` | Factions allowed here | 1 |

### `LibraryMapLists` (BFME)

Contains one `LibraryMaps` chunk per player: `uint32` count, then a `string` per library map. Library maps (`libraries.big`) hold scripts that several maps share.

### `PlayerScriptsList`

Contains one `ScriptList` per player, in the order of `SidesList`:

```text
PlayerScriptsList
  ScriptList
    Script
      OrCondition               alternatives: one of them must be true
        Condition               all in an OrCondition must be true
      ScriptAction              run if the conditions are true
      ScriptActionFalse         run if they are false
    ScriptGroup
      Script
      ScriptGroup               since version 3 (BFME)
```

`PlayerScriptsList`, `ScriptList` and `OrCondition` have no fields of their own.

`ScriptGroup`:

| Type | Field | Since version |
|---|---|---|
| `string` | Name | 1 |
| `bool` | Active | 1 |
| `bool` | Subroutine | 2 |

Version 3 (BFME) allows groups inside groups.

`Script`:

| Type | Field | Since version |
|---|---|---|
| `string[4]` | Name, comment, comment on the conditions, comment on the actions | 1 |
| `bool[6]` | Active, one shot, easy, normal, hard, subroutine | 1 |
| `int32` | Seconds between evaluations, 0 for every frame | 2 (Generals) |
| `bool` | Run the actions one after the other | 3 (BFME II) |
| `bool` | Repeat them | 3 |
| `int32` | Number of repetitions | 3 |
| `uint8` | Kind of target: team or unit | 3 |
| `string` | Name of the target | 3 |
| `string` | Unknown | 4 (BFME II) |

`Condition`:

| Type | Field | Since version |
|---|---|---|
| `int32` | Number of the condition | 1 |
| `namekey` | Internal name of the condition | 4 (Zero Hour) |
| `int32` | Number of parameters | 1 |
| | The parameters | 1 |
| `int32` | Enabled | 5 (BFME II) |
| `int32` | Inverted | 5 (BFME II) |

Version 6 (BFME II) has the layout of 5. `ScriptAction` and `ScriptActionFalse` are the same without "inverted": the internal name since version 2 (Zero Hour), "enabled" since version 3 (BFME II).

**The internal name decides, not the number.** If they do not match, Zero Hour searches for the name. The numbers differ between the games.

A parameter starts with an `int32` type. Type 16 (a coordinate) is followed by `float32[3]`, every other type by `int32`, `float32` and `string`; the type decides which of the three counts. Highest type found in the files: 49 in Generals, 51 in Zero Hour, 63 in BFME, 77 in BFME II and ROTWK.

## Area and water chunks

In Generals, Zero Hour and BFME, trigger areas, lakes and rivers are all in `PolygonTriggers`. BFME II has a chunk for each kind.

### `PolygonTriggers` (until BFME)

`int32` count, then per area:

| Type | Field | Since version |
|---|---|---|
| `string` | Name | 1 |
| `string` | WorldBuilder layer | 4 (Zero Hour) |
| `int32` | ID | 1 |
| `bool` | Is water | 2 |
| `bool`, `int32` | Is a river; index of its first point | 3 (Generals) |
| `string[6]` | Textures: river, noise, alpha edge, sparkle, bump map, sky | 5 (BFME) |
| `bool` | Additive blending | 5 |
| `uint8[4]` | Color, the fourth byte is unused | 5 |
| `float32[2]` | Scroll speed of the texture, U and V | 5 |
| `float32` | Alpha | 5 |
| `int32` | Number of points | 1 |
| `int32[3]` | Per point: X, Y, Z. For water, Z is the height of the surface | 1 |

Version 1 had no water areas; the reader adds one around the whole map.

### `TriggerAreas` (BFME II)

`uint32` count, then per area `string` name, `string` layer, `uint32` ID, `uint32` number of points, `float32[2]` per point, and a `uint32` that is always 0.

### `StandingWaterAreas` (BFME II)

`uint32` count, then per area:

| Type | Field |
|---|---|
| `uint32` | ID |
| `string`, `string` | Name, layer |
| `float32` | Scroll speed of the texture |
| `bool` | Additive blending |
| `string`, `string` | Bump map, sky texture |
| `uint32`, `float32[2][]` | Number of points, the points |
| `uint32` | Height of the water |
| `string`, `string` | FX shader, depth colors |

### `RiverAreas` (BFME II)

`uint32` count, then per river:

| Type | Field |
|---|---|
| `uint32` | ID |
| `string`, `string` | Name, layer |
| `float32` | Scroll speed of the texture |
| `bool` | Additive blending |
| `string[4]` | Textures: river, noise, alpha edge, sparkle |
| `uint8[4]` | Color, the fourth byte is unused |
| `float32` | Alpha |
| `uint32` | Height of the water |
| `string` | Lowest level of detail that shows the river |
| `uint32`, `float32[4][]` | Number of lines across the river, and both ends of each |

Versions 1 and 2 have the same layout.

### `StandingWaveAreas` (BFME II)

Waves at the shore. `uint32` count, then per area:

| Type | Field | Since version |
|---|---|---|
| `uint32` | ID | 1 |
| `string`, `string` | Name, layer | 1 |
| `float32` | Scroll speed of the texture | 1 |
| `bool` | Additive blending | 1 |
| `uint32`, `float32[2][]` | Number of points, the points | 1 |
| `uint32` | Always 0 | 1 |
| `uint32[9]` | Final width, final height, initial width fraction, initial height fraction, initial velocity, time to fade, time to compress, time offset of the second wave, distance from the shore | 1 |
| `string` | Texture | 1 |
| `uint32` | PCA wave enabled | 2 |

## Lighting and environment chunks

### `GlobalLighting`

A light is `float32[9]`: ambient color, diffuse color, and the direction in which the light travels.

| Type | Field | Since version |
|---|---|---|
| `int32` | Time of day of the map: 1 morning, 2 afternoon, 3 evening, 4 night | 1 |
| | For each of the four times of day: | |
| light | - terrain, sun | 1 |
| light | - objects, sun | 1 |
| light, light | - objects, two more lights | 2 |
| light, light | - terrain, two more lights | 3 (Generals) |
| light, light, light | - infantry, three lights | 7 (BFME) |
| 4 bytes | Versions up to 3: shadow color (ARGB), optional. Since version 7: a `float32`, 2.0 in almost all files and 1.0 in the others | |
| 44 bytes | Unknown | 7 (BFME) |
| `float32[3]` | Color; OpenSAGE calls it "no cloud factor" | 8 (BFME II) |

Versions 4 to 6 do not occur in any file.

### `EnvironmentData` (BFME)

| Type | Field | Since version |
|---|---|---|
| `float32` | Depth at which water reaches its full opacity | 3 |
| `float32` | Opacity of deep water | 3 |
| `bool` | Stretch the macro texture over the map | 2 or earlier |
| `string`, `string` | Macro texture, cloud texture | 2 or earlier |

Both versions occur in BFME.

### `SkyboxSettings` (BFME)

`float32[3]` position, `float32` scale, `float32` rotation, `string` texture scheme. In all BFME files, in about half of those of BFME II, and in none of ROTWK.

### `PostEffectsChunk` (BFME II)

`uint8` count, then per effect `string` name, `float32` blend factor, `string` lookup image. The only effect in the files is `LookupTablePostEffect`, which changes the colors of the picture.

## Camera chunks

### `NamedCameras` (BFME)

`uint32` count, then per camera `float32[3]` target, `string` name, and `float32[6]`: pitch, roll, yaw, zoom, field of view, unknown.

### `CameraAnimationList` (BFME II)

`uint32` count, then per animation:

| Type | Field |
|---|---|
| `char[4]` | Kind, stored backwards: `eerf` (free) or `kool` (look at) |
| `string` | Name |
| `uint32`, `uint32` | Number of frames, start offset |
| | Kind "free": one list of key frames. Kind "look": two lists, for the camera and for its target |

A list is a `uint32` count and the key frames. Each begins with a `uint32` frame and a `char[4]` interpolation, also stored backwards (`catm` or `line`):

| List | Rest of the key frame |
|---|---|
| free | `float32[3]` position, `float32[4]` rotation, `float32` field of view |
| look, camera | `float32[3]` position, `float32` roll, `float32` field of view |
| look, target | `float32[3]` position |

Versions 1 and 3 have the same layout.

## Chunks of `.scb` files

WorldBuilder exports scripts to `.scb` files, together with what the scripts refer to. Besides `PlayerScriptsList`, `ObjectsList`, `PolygonTriggers` or `TriggerAreas`, `WaypointsList` and the camera chunks, these contain:

| Chunk | Content | Game |
|---|---|---|
| `ScriptsPlayers` | Version 1: `int32` count, then a `string` per player. Version 2 starts with an additional `int32`; if it is not 0, a `dict` follows each name | 1: Generals, 2: Zero Hour |
| `ScriptTeams` | One `dict` per team up to the end of the chunk, without a count | Generals |
| `ScriptImportSize` | Two `int32`, presumably the size of the import dialog | BFME |

Only ROTWK ships `.scb` files (five). The entries for the other games come from the source code and, for `ScriptImportSize`, from the name in BFME's WorldBuilder.

## Chunks that do not ship

| Chunk | Content |
|---|---|
| `FUNKY_TILING` | `int32` tiling mode. Only compiled in with `EVAL_TILING_MODES` |
| `MapPreview` | `int32` width and height, then an `int32` per pixel. The code that writes it is commented out; WorldBuilder saves the preview as a `.tga` file |

## Support in this repository

Generals and Zero Hour read their own chunks. Newer chunks are skipped, but **newer versions of known chunks are not rejected**: the parsers only check for minimum versions. A BFME map would go wrong there, for example because its heights have 16 bits.

The BFME build also reads `HeightMapData` 5, `BlendTileData` 10 to 15, `SidesList` 5 and 6 with `Teams` and `PlayerScriptsList`, `ScriptGroup` 3, `PolygonTriggers` 5 and `GlobalLighting` 7. Some of it is read but not used yet: the additional flags of the cells, the look of the water, the lights for infantry and the value for shadows. Script actions and conditions that Zero Hour does not have do nothing.

It skips `BuildLists`, `MPPositionList`, `LibraryMapLists`, `CastleTemplates`, `EnvironmentData`, `NamedCameras` and `SkyboxSettings`.

Objects name their owner as `player/team`, because several players can have teams of the same name. If there is no such team, and the name begins with `Plyr`, the original takes the first team of the player whose faction has the rest of the name: `PlyrGondor/...` is for `FactionGondor`.

| Chunk | Code |
|---|---|
| Container | [DataChunk.cpp](../Common/GameEngine/Source/Common/System/DataChunk.cpp) |
| Terrain, objects, lighting | [WorldHeightMap.cpp](../Common/GameEngineDevice/Source/W3DDevice/GameClient/WorldHeightMap.cpp), written by [WHeightMapEdit.cpp](../Common/Tools/WorldBuilder/src/WHeightMapEdit.cpp) |
| Players, teams | [SidesList.cpp](../GeneralsMD/Code/GameEngine/Source/GameLogic/Map/SidesList.cpp) |
| Scripts | [Scripts.cpp](../Common/GameEngine/Source/GameLogic/ScriptEngine/Scripts.cpp) |
| Areas | [PolygonTrigger.cpp](../GeneralsMD/Code/GameEngine/Source/GameLogic/Map/PolygonTrigger.cpp) |
| Waypoints | [TerrainLogic.cpp](../GeneralsMD/Code/GameEngine/Source/GameLogic/Map/TerrainLogic.cpp) |

The links go to the Zero Hour version where the games have separate files.
