# Savegame file format

A savegame contains the state of all subsystems of the engine: the map, every object with all its modules, players, scripts, particles, shroud and so on. Each class writes its own members, so the file has a simple outer structure, but the details are spread over several hundred classes.

This document covers the container, the encoding of the basic types, the content of every block at the top level, and what each game changed. It does not describe the data of the individual modules. "BFME" is The Battle for Middle-earth, "ROTWK" is The Rise of the Witch-king.

- [How the history was determined](#how-the-history-was-determined)
- [What each game added](#what-each-game-added)
- [Container of Generals and Zero Hour](#container-of-generals-and-zero-hour)
- [Basic types](#basic-types)
- [Versions](#versions)
- [Blocks](#blocks)
- [CHUNK_GameState](#chunk_gamestate)
- [CHUNK_Campaign](#chunk_campaign)
- [CHUNK_GameStateMap](#chunk_gamestatemap)
- [CHUNK_GameLogic](#chunk_gamelogic)
- [CHUNK_GameClient](#chunk_gameclient)
- [Other blocks](#other-blocks)
- [Changes from Generals to Zero Hour](#changes-from-generals-to-zero-hour)
- [Container of BFME and later](#container-of-bfme-and-later)
- [Blocks of BFME and later](#blocks-of-bfme-and-later)
- [Pitfalls](#pitfalls)
- [Support in this repository](#support-in-this-repository)

## How the history was determined

- **Generals and Zero Hour:** the source code in this repository, checked against 156 savegames from the test data of [OpenSAGE](https://github.com/OpenSAGE/OpenSAGE) (123 from Generals, 33 from Zero Hour).
- **BFME, BFME II, ROTWK:** the executables, with the help of the reconstructed sources of [Open-BFME-1](https://github.com/Open-BFME/Open-BFME-1) (BFME 1.03) and [BFME2-Rebuild](https://github.com/Open-BFME/BFME2-Rebuild) (BFME II 1.06). **No savegame of these games was available**, so their layouts are not checked against real files.

What was checked in the 156 files:

- The blocks, their order and their sizes, up to the last byte of every file.
- `CHUNK_GameState`, `CHUNK_Campaign`, `CHUNK_GameStateMap` and `CHUNK_GameClient` end exactly where the layouts below say. For the last one, the data of the single drawables was skipped by its size. No file contains a Generals' Challenge game, so that part of `CHUNK_Campaign` is not checked.
- In `CHUNK_GameLogic`, the table of contents and all objects (skipped by their size), but not the fields after them.

The other blocks are described from the code only.

## What each game added

| Game | Changes |
|---|---|
| Generals | The format: 17 named blocks with a size, extension `.sav` |
| Zero Hour | Same container and blocks. Higher versions in 19 classes and more than 40 new classes, see [below](#changes-from-generals-to-zero-hour) |
| BFME | New container with a file header, block markers and absolute positions. 8 new blocks, still `.sav` |
| BFME II | 7 more blocks. An extension per game mode: `.BfME2Campaign`, `.BfME2Skirmish`, `.BfME2WotR`, `.BfME2WotRMP` |
| ROTWK | None found in the container: the same blocks in the same order, and the same extensions |

## Container of Generals and Zero Hour

There is no magic and no version for the whole file. It starts directly with the first block. Each block consists of:

| Type | Field |
|---|---|
| `astring` | Name, e.g. `CHUNK_GameState` |
| `int32` | Size of the data that follows, in bytes |
| | Data |

After the last block follows the name `SG_EOF`, without a size. It is the end of the file.

Blocks can be nested. Objects, drawables and modules are blocks of their own, but there only the size is written, without a name.

There are two kinds of savegames:

| File type | Content |
|---|---|
| 0, normal | All 17 blocks |
| 1, mission | Only `CHUNK_GameState` and `CHUNK_Campaign`. Written between two missions of a campaign. The game starts the next mission from the beginning |

The files are stored in the folder `Save` in the user data folder. Their names are numbers, starting with `00000000.sav`; a new savegame gets the lowest free one.

## Basic types

All values are little-endian and stored without padding.

| Type | Encoding |
|---|---|
| `Bool`, `int8`, `uint8` | 1 byte |
| `int16`, `uint16` | 2 bytes |
| `int32`, `uint32`, `float`, enums | 4 bytes |
| Object ID, drawable ID, team ID | `uint32`, 0 is none |
| `astring` | `uint8` length, then that many 8-bit characters, not terminated |
| `wstring` | `uint8` length, then that many UTF-16 characters, not terminated |
| `Coord3D` | `float` x, y, z |
| `Matrix3D` | Version (1), then 12 `float`: three rows of four |
| Object ID list | Version (1), `uint16` count, object IDs |
| Science | `astring` name |
| Science list | Version (1), `uint16` count, `astring` names |
| Upgrade mask | Version (1), `uint16` count, `astring` names of the upgrades that are set |
| Bit flags (status, kinds, model conditions) | Version (1), `int32` count, `astring` names of the flags that are set |

Sciences, upgrades and flags are stored by name. A savegame therefore survives that INI files or enums are reordered. Enums stored as a number do not have this protection.

Strings cannot be longer than 255 characters. Saving fails if one is.

## Versions

Every class starts its data with a `uint8` version. Derived classes write their own version first, then the data of the base class with its version, then their own fields.

- New fields are added at the end with a check like `if( version >= 3 )`, so newer code can read older data.
- A version higher than the one the code knows aborts loading.
- The versions are independent of each other. The version of a savegame is effectively that of all its classes.

As a consequence, Generals can't load a savegame of Zero Hour. Zero Hour accepts the versions of Generals, but whether such a savegame works was not tested.

## Blocks

In the order in which they are written. "Version" is the first byte of the block, as found in the files.

| Block | Content | Generals | Zero Hour |
|---|---|---|---|
| `CHUNK_GameState` | Description, date, mission: what the load menu shows | 2 | 2 |
| `CHUNK_Campaign` | Campaign, mission, rank points, difficulty | 3 | 5 |
| `CHUNK_GameStateMap` | The complete `.map` file, game mode, skirmish settings | 2 | 2 |
| `CHUNK_TerrainLogic` | Active map boundary, moving water | 1 | 1 |
| `CHUNK_TeamFactory` | Teams | 1 | 1 |
| `CHUNK_Players` | Players: money, upgrades, sciences, AI, score | 1 | 1 |
| `CHUNK_GameLogic` | Frame number and all objects | 9 | 10 |
| `CHUNK_Radar` | Objects and events on the radar | 1 | 1 |
| `CHUNK_ScriptEngine` | Counters, flags, timers, named objects | 5 | 5 |
| `CHUNK_SidesList` | State of the scripts of each player | 1 | 1 |
| `CHUNK_TacticalView` | Camera angle and position | 1 | 1 |
| `CHUNK_GameClient` | All drawables, briefing texts | 3 | 3 |
| `CHUNK_InGameUI` | Timers and superweapon displays | 2 | 3 |
| `CHUNK_Partition` | Shroud | 2 | 2 |
| `CHUNK_ParticleSystem` | Particle systems | 1 | 1 |
| `CHUNK_TerrainVisual` | Terrain heights, trees, props | 2 | 3 |
| `CHUNK_GhostObject` | Remembered images of buildings in the fog | 1 | 1 |

On loading, the blocks are handled in the order of the file. This order matters, because later blocks refer to things that earlier ones created: `CHUNK_GameStateMap` loads the map, `CHUNK_GameLogic` creates the objects, `CHUNK_GameClient` expects them to exist. Unknown blocks are skipped.

## CHUNK_GameState

| Type | Field | Since version |
|---|---|---|
| `uint8` | Version | |
| `int32` | File type: 0 normal, 1 mission | 2 |
| `astring` | Map of the next mission, empty for normal savegames | 2 |
| `uint16[8]` | Local date: year, month, day, day of the week (0 = Sunday), hour, minute, second, milliseconds | |
| `wstring` | Description entered by the player | |
| `astring` | Name of the map: the `mapName` property of the map, or its file name if there is none | |
| `astring` | Name of the campaign, e.g. `usa`, empty outside of a campaign | |
| `int32` | Index of the mission, starting at 0, or -1 outside of a campaign | |

It is always the first block, so the load menu only needs to read the beginning of the file.

## CHUNK_Campaign

| Type | Field | Since version |
|---|---|---|
| `uint8` | Version | |
| `astring` | Current campaign | |
| `astring` | Current mission | |
| `int32` | Rank points | 2 |
| `int32` | Difficulty: 0 easy, 1 normal, 2 hard | 3 |
| `Bool` | It is a Generals' Challenge campaign. If so, a [`SkirmishGameInfo`](#skirmishgameinfo) follows | 4 (Zero Hour) |
| `int32` | Index of the player's `PlayerTemplate` in the Challenge | 5 (Zero Hour) |

The same data is stored a second time in `CHUNK_GameLogic`.

## CHUNK_GameStateMap

| Type | Field | Since version |
|---|---|---|
| `uint8` | Version | |
| `astring` | Path under which the map is extracted, `save\<name>.map` | |
| `astring` | Path of the original map | |
| `int32` | Game mode: 0 single player, 1 LAN, 2 skirmish, 5 internet | 2 |
| `int32` | Size of the map file | |
| | The `.map` file, see [MAP.md](MAP.md) | |
| `uint32` | Next free object ID | |
| `uint32` | Next free drawable ID | |
| | [`SkirmishGameInfo`](#skirmishgameinfo), only in game mode 2 | |

The map is stored byte for byte as it is on disk, usually compressed (`EAR\0`). While loading, the game extracts it to the `Save` folder and loads it from there. These temporary files are deleted before the next savegame is loaded.

The paths are lower case and start with `save\`, `maps\` or `userdata\maps\`, so they don't depend on the computer.

### SkirmishGameInfo

| Type | Field | Since version |
|---|---|---|
| `uint8` | Version: 2 in Generals, 4 in Zero Hour | |
| `int32` | Preorder mask | |
| `int32` | CRC interval | |
| `Bool` | In game | |
| `Bool` | In progress | |
| `Bool` | Surrendered | |
| `int32` | Game ID | |
| `int32` | Number of slots, always 8 | |
| | 8 slots, see below | |
| `uint32` | Local IP | |
| `astring` | Path of the map | |
| `uint32` | CRC of the map | |
| `uint32` | Size of the map | |
| `int32` | Bit mask of the files that belong to the map | |
| `int32` | Random seed | |
| `uint16` | Superweapon restriction | 3 (Zero Hour) |
| `Bool` | Obsolete | only 3 |
| | Starting cash: `uint8` version, `uint32` amount | 3 (Zero Hour) |

Each slot:

| Type | Field | Since version |
|---|---|---|
| `int32` | State: 0 open, 1 closed, 2 easy, 3 medium, 4 brutal computer player, 5 human | |
| `wstring` | Name | 2 |
| `Bool` | Accepted | |
| `Bool` | Muted | |
| `int32` | Color | |
| `int32` | Start position | |
| `int32` | Faction, index of the `PlayerTemplate` | |
| `int32` | Team | |
| `int32` | Color, start position and faction as originally chosen, before random values were resolved (three values) | |

## CHUNK_GameLogic

| Type | Field | Since version |
|---|---|---|
| `uint8` | Version | |
| `uint32` | Frame | |
| | Table of contents, see below | |
| `uint32` | Number of objects | |
| | The objects, see below | |
| | Campaign, the same data as in [`CHUNK_Campaign`](#chunk_campaign) | |
| | Cave system (the tunnels between caves) | |
| `Bool` | Score is counted | 2 |
| `uint32` | Number of areas, then per area `int32` ID and its data | 3 |
| `int32` | Rank level limit | 5 |
| | Buildings that are being sold | 6 |
| | Changed build permissions: `astring` template, `int32` status, until an empty name | 7 |
| `Bool` | Show markers behind buildings | 8 |
| `Bool` | Draw icons | 8 |
| `Bool` | Dynamic level of detail | 8 |
| `int32` | Maximum lifetime of wrecks set by a script | 8 |
| | Changed control bar buttons: `astring` slot, `astring` button, until an empty slot | 8 |
| `int32` | Rank points added at the start of the game | 9 |
| `uint16` | Superweapon restriction | 10 (Zero Hour) |

The code has no field that depends on version 4.

**Table of contents.** Objects refer to their template by a number instead of its name:

| Type | Field |
|---|---|
| `uint8` | Version (1) |
| `uint32` | Number of entries |
| | Per entry: `astring` template name, `uint16` number, starting at 1 |

**Objects:**

| Type | Field |
|---|---|
| `uint16` | Number from the table of contents |
| `int32` | Size of the data |
| | Data of the object |

If the template no longer exists, the object is skipped with the help of its size.

The data of an object starts with `uint8` version (7 in Generals, 9 in Zero Hour) and `uint32` object ID, followed by the position as a matrix, the team, the producer, the drawable, its name, status, geometry, vision, experience, upgrades and more. After that come the modules:

| Type | Field |
|---|---|
| `uint16` | Number of modules |
| | Per module: `astring` module tag from the INI file, `int32` size, data |

Modules are found by their tag. A module that no longer exists is skipped. The tag in the INI file must therefore not change if savegames are to remain valid.

After the modules follow the weapons, the special powers and the command set.

## CHUNK_GameClient

| Type | Field | Since version |
|---|---|---|
| `uint8` | Version | |
| `uint32` | Frame of the client | |
| | Table of contents, same structure as in `CHUNK_GameLogic` | |
| `uint16` | Number of drawables | |
| | Per drawable: `uint16` number from the table of contents, `int32` size, `uint32` ID of its object or 0, data | |
| `int32` | Number of briefing lines, then the lines as `astring` | 2 |

The size includes the object ID. The number of drawables is 16 bits wide, that of the objects 32.

The data of a drawable starts with version 5 in Generals and 7 in Zero Hour.

## Other blocks

**`CHUNK_TerrainLogic`**: the version of the derived class (1), then that of `TerrainLogic` (2). `int32` active boundary, `int32` number of moving water areas. Per area `int32` trigger ID and four `float`: change per frame, target height, damage, current height.

**`CHUNK_TeamFactory`**: `uint32` next free team ID, `uint16` number of team prototypes. Per prototype `uint32` ID and its data, which includes the instances of the team. The number must match that of the map.

**`CHUNK_Players`**: `int32` number of players, then their data (version 8 in both games). The number must match that of the map.

**`CHUNK_Radar`**: two `Bool` (hidden, forced on), the list of the local player's objects and that of all others, `uint16` number of events, the events, `int32` next free and `int32` last event.

**`CHUNK_ScriptEngine`**: in this order the sequential scripts that are running, counters (including timers), flags, attack priorities, named objects, screen fade, finished videos and sounds, special powers, upgrades and sciences per player, wind, difficulty. Version 2 added named shroud reveals and object type lists, version 3 the difficulty bonus, version 4 the current music track, version 5 the choice of targets.

**`CHUNK_SidesList`**: `int32` number of players. Per player a `Bool` for whether there is a script list, then its data. Only the state is stored, such as whether a script is active. The scripts themselves come from the embedded map.

**`CHUNK_TacticalView`**: `float` angle, `float` x, y, z.

**`CHUNK_InGameUI`**: `int32` frame of the last flashing, two `Bool`, `int32` number of timers and the timers (since version 2). `Bool` superweapons hidden by a script. Then one entry per superweapon display, starting with the `int32` player index, until an index of -1.

**`CHUNK_Partition`**: `float` cell size, `int32` number of cells, the shroud state of each cell, and since version 2 the reveals that will expire. Cell size and number must match those of the running game.

**`CHUNK_ParticleSystem`**: `uint32` last system ID, `uint32` number of systems. Per system `astring` template name and its data. An empty name stands for a system that is not saved; no data follows.

**`CHUNK_TerrainVisual`**: the version of the derived class, then that of `TerrainVisual` (1). `Bool` water grid active, followed by its data if so. Since version 2 `int32` size and the terrain heights, one byte per vertex. Since version 3 (Zero Hour) the trees and props.

**`CHUNK_GhostObject`**: for buildings that a player has seen but that are now in the fog. After the base class a `uint16` count, then per entry `uint32` object ID and its data.

## Changes from Generals to Zero Hour

These classes have a higher version in Zero Hour:

| Class | Generals | Zero Hour |
|---|---|---|
| `CampaignManager` | 3 | 5 |
| `ChinookAIUpdate` | 1 | 2 |
| `DamageInfoInput` | 1 | 3 |
| `DeliverPayloadAIUpdate` | 3 | 5 |
| `DeployStyleAIUpdate` | 3 | 4 |
| `Drawable` | 5 | 7 |
| `Energy` | 2 | 3 |
| `GameLogic` | 9 | 10 |
| `InGameUI` | 2 | 3 |
| `MissileAIUpdate` | 4 | 6 |
| `Object` | 7 | 9 |
| `OpenContain` | 1 | 2 |
| `ParticleUplinkCannonUpdate` | 2 | 3 |
| `ProjectileStreamUpdate` | 1 | 2 |
| `RailroadBehavior` | 2 | 3 |
| `SkirmishGameInfo` | 2 | 4 |
| `SpyVisionUpdate` | 1 | 2 |
| `StealthUpdate` | 1 | 2 |
| `W3DTerrainVisual` | 2 | 3 |

`Object` 8 stores the status as bit flags with names instead of a `uint32`, `Object` 9 adds a second record of revealed shroud.

The new classes belong to the new modules (e.g. `SpectreGunshipUpdate`, `HelixContain`, the `Sabotage...CrateCollide` modules), to the retaliation behaviour of the AI (`AIGuardRetaliate...`) and to the statistics (`AcademyStats`).

## Container of BFME and later

The file now has a header:

| Type | Field |
|---|---|
| `uint32` | `0x45414C41`, "EALA" |
| `uint32` | `0x52545332`, "RTS2", or `0x52545331`, "RTS1" |
| `int32` | Version, 1. Only present with "RTS2" |
| `int32` | 1 if the file contains debug information, else 0 |

The magics are written as numbers, so the bytes in the file appear reversed: `ALAE2STR`.

All three games write "RTS2" and also read "RTS1". An older version of BFME presumably wrote the latter: the notes in OpenSAGE describe a file with that header.

Then follow the blocks, again up to the name `SG_EOF`:

| Type | Field |
|---|---|
| `astring` | Name |
| `uint32` | `0x424C4F4B`, "BLOK" (`KOLB` in the file) |
| `uint32` | **Position of the end of the block**, counted from the beginning of the file |
| | Data |

Nested blocks have the marker and the end position as well. With debug information, every value is preceded by a four-character type code, "BLOK" is followed by the name of the block, and the block ends with `0x45424C4B`, "EBLK". A record "DSCR" can precede a block.

Other differences:

- Strings can be longer: if the length byte is 255, an `int32` with the actual length follows.
- The code states an oldest supported version for each class besides the current one, and rejects anything older.
- Raw data starts with its size as `uint32`.

## Blocks of BFME and later

The blocks of Generals are all still there, in the same order. ✓ marks the new ones, in the order of the file.

| Position | Block | BFME | BFME II, ROTWK |
|---|---|---|---|
| Before `CHUNK_GameState` | `CHUNK_LivingWorldLogic` | ✓ | ✓ |
| | `CHUNK_Audio` | ✓ | ✓ |
| After `CHUNK_Campaign` | `CHUNK_Palantir` | ✓ | ✓ |
| After `CHUNK_Partition` | `CHUNK_Shroud` | ✓ | ✓ |
| | `CHUNK_Collision` | ✓ | ✓ |
| After `CHUNK_GhostObject` | `CHUNK_VictorySystem` | ✓ | ✓ |
| | `CHUNK_TaintManager` | ✓ | ✓ |
| | `CHUNK_WeatherSystem` | ✓ | ✓ |
| | `CHUNK_SkirmishAISystem` | – | ✓ |
| | `CHUNK_MineshaftPortalNetworkManager` | – | ✓ |
| | `CHUNK_AiOrdersManager` | – | ✓ |
| | `CHUNK_SpellStore` | – | ✓ |
| | `CHUNK_ObjectivesMenu` | – | ✓ |
| | `CHUNK_MissionObjectives` | – | ✓ |
| | `CHUNK_FireLogicSystem` | – | ✓ |

`CHUNK_GameState` is no longer the first block. A program that shows a list of savegames has to skip two blocks first.

**Reduced savegames.** A mission savegame of BFME contains `CHUNK_LivingWorldLogic`, `CHUNK_Audio`, `CHUNK_GameState`, `CHUNK_Campaign` and `CHUNK_Palantir`. BFME II and ROTWK have two reduced sets instead: these five plus `CHUNK_GameStateMap` and `CHUNK_GameLogic`, and the same without `CHUNK_Palantir`. When each is used was not examined.

**`CHUNK_GameState`** in BFME has version 1 but the fields of version 2 from Generals, in the same order. In BFME II the block contains a separate class with more fields, among them previews of the map and the settings of the lobby. Its layout was not examined.

**`CHUNK_GameStateMap`** in BFME has version 2. After the game mode comes a real nested block with the map: its size as `uint32` twice, then the file. A `Bool` follows, and if it is 1, a second block with the `.wak` file of the same name (waves on the shore). Then the IDs as in Generals.

The contents of the other blocks were not examined.

## Pitfalls

- **Versions don't identify the game.** The versions start again in BFME, and a block like `CHUNK_TerrainVisual` has two version bytes in a row. In the examined files `CHUNK_Campaign` is the easiest way to tell Generals (3) from Zero Hour (5).
- **Sizes and end positions.** The number before the data is a size in Generals and Zero Hour, but an absolute position in BFME and later.
- **A savegame needs the data of the game.** The numbers of players, teams and shroud cells are not used to create these things but compared with what the map and the INI files produced. Loading is aborted if they differ.
- **Classes without a name.** Apart from modules, nothing in the file says which class wrote the data. A program that wants to read objects completely needs the module definitions from the INI files.

## Support in this repository

The games here load and save the format of Generals and Zero Hour. There is no support for BFME and later: the file header would be taken for the name of a block.

New fields need a higher `currentVersion` and a check for it when loading. The original game rejects savegames with a higher version, so this ends the compatibility in that direction.

| Part | Code |
|---|---|
| Blocks, `CHUNK_GameState` | [GameState.cpp](../GeneralsMD/Code/GameEngine/Source/Common/System/SaveGame/GameState.cpp) |
| `CHUNK_GameStateMap` | [GameStateMap.cpp](../GeneralsMD/Code/GameEngine/Source/Common/System/SaveGame/GameStateMap.cpp) |
| Basic types | [Xfer.cpp](../GeneralsMD/Code/GameEngine/Source/Common/System/Xfer.cpp), [BitFlagsIO.h](../GeneralsMD/Code/GameEngine/Include/Common/BitFlagsIO.h) |
| Reading and writing of files | [XferLoad.cpp](../Common/GameEngine/Source/Common/System/XferLoad.cpp), [XferSave.cpp](../Common/GameEngine/Source/Common/System/XferSave.cpp) |
| `CHUNK_GameLogic`, objects | [GameLogic.cpp](../GeneralsMD/Code/GameEngine/Source/GameLogic/System/GameLogic.cpp), [Object.cpp](../GeneralsMD/Code/GameEngine/Source/GameLogic/Object/Object.cpp) |
| `CHUNK_GameClient`, drawables | [GameClient.cpp](../GeneralsMD/Code/GameEngine/Source/GameClient/GameClient.cpp), [Drawable.cpp](../GeneralsMD/Code/GameEngine/Source/GameClient/Drawable.cpp) |

The same `xfer` functions also compute the CRC with which network games and [replays](REPLAY.md) detect that they went out of sync.

The links go to the Zero Hour version where the games have separate files.
