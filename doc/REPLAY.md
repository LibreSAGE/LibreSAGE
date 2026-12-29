# Replay file format

A replay does not contain a recording of what happened. It contains the settings of the game and every command the players gave, each with the logic frame it was executed on. Playback starts the same game again and feeds it those commands. This only works if the simulation behaves exactly as it did during recording, so a replay needs the matching game version, INI files and map.

This document covers the header, the command stream, and what each game changed. "BFME" is The Battle for Middle-earth, "ROTWK" is The Rise of the Witch-king.

- [How the history was determined](#how-the-history-was-determined)
- [What each game added](#what-each-game-added)
- [Basics](#basics)
- [Header of Generals and Zero Hour](#header-of-generals-and-zero-hour)
- [Game options string](#game-options-string)
- [Command stream](#command-stream)
- [Commands](#commands)
- [Consistency checks](#consistency-checks)
- [Header of BFME and later](#header-of-bfme-and-later)
- [Pitfalls](#pitfalls)
- [Support in this repository](#support-in-this-repository)

## How the history was determined

- **Generals and Zero Hour:** the source code in this repository, checked against 52 replays (36 from Generals, whose header says version 1.7, and 16 from Zero Hour 1.04). All of them parse to the last byte with the layout below. One comes from a faulty build, see [Pitfalls](#pitfalls).
- **BFME, BFME II, ROTWK:** the executables, with the help of the reconstructed sources of [Open-BFME-1](https://github.com/Open-BFME/Open-BFME-1) (BFME 1.03) and [BFME2-Rebuild](https://github.com/Open-BFME/BFME2-Rebuild) (BFME II 1.06). **No replay of these games was available**, so their layouts are not checked against real files.

## What each game added

The format has no version number. Only the magic and the version of the game tell the variants apart.

| Game | Changes |
|---|---|
| Generals | The format: magic `GENREP`, extension `.rep` |
| Zero Hour | Same magic and header. More keys in the [game options](#game-options-string), the command `ENABLE_RETALIATION_MODE`, and an angle for `DO_SPECIAL_POWER_AT_LOCATION`. Campaign and Generals' Challenge games are no longer recorded |
| BFME | Magic `BFMEREPL`. The desync flag became an interval and a frame number; two more header fields. New command numbers |
| BFME II | Magic `BFME2RPL`, extension `.BfME2Replay`. Version number and executable CRC are gone from the header. New command numbers, including those of the War of the Ring mode |
| ROTWK | None found. It has the same magic as BFME II, and the code that writes the header is the same apart from memory offsets |

## Basics

All values are little-endian and stored without padding.

| Type | Size | Meaning |
|---|---|---|
| `Bool` | 1 | 0 or 1 |
| `time` | 4 | Seconds since 1970 (UTC) |
| `SYSTEMTIME` | 16 | Eight `uint16`: year, month, day of the week (0 = Sunday), day, hour, minute, second, milliseconds. Local time |
| `astring` | | 8-bit characters, terminated by a zero byte |
| `wstring` | | UTF-16 characters, terminated by a zero character |

The game always records to `Replays\00000000.rep` in the user data folder and overwrites that file. "Save replay" copies it to another name.

The simulation runs at 30 logic frames per second, so `frames / 30` is the length in game time.

## Header of Generals and Zero Hour

| Offset | Type | Field |
|---|---|---|
| 0 | `char[6]` | `GENREP`, without a terminating zero |
| 6 | `time` | Start of the game |
| 10 | `time` | End of the game |
| 14 | `uint32` | Length in frames |
| 18 | `Bool` | The game went out of sync |
| 19 | `Bool` | "Quit early". Reserved, but no code sets it |
| 20 | `Bool[8]` | Player in this slot was disconnected |
| 28 | `wstring` | Name of the replay. Always the localized text "Last Replay"; the game does not use it |
| | `SYSTEMTIME` | Date of the recording |
| | `wstring` | Version as text, localized, e.g. `Version 1.04` |
| | `wstring` | Build time, e.g. `Mar 10 2005 13:47:03` |
| | `uint32` | Version number: major in the upper 16 bits, minor in the lower ones. `0x00010004` is 1.04 |
| | `uint32` | CRC of the executable |
| | `uint32` | CRC of the INI files |
| | `astring` | [Game options](#game-options-string) |
| | `astring` | Slot of the local player as decimal text, `0` to `7`, or `-1` if there is none |
| | `int32` | Difficulty: 0 easy, 1 normal, 2 hard |
| | `int32` | Game mode, see below |
| | `int32` | Rank points at the start |
| | `int32` | Frame rate limit chosen for the game, 0 if none was given |

The fields from offset 6 to 27 are written as zeros first and filled in later: the start time when the game starts, the flags when the event happens, the end time and length when the game ends. Their offsets are fixed because of this.

| Game mode | |
|---|---|
| 0 | Single player |
| 1 | LAN |
| 2 | Skirmish |
| 3 | Replay |
| 4 | Shell (the map behind the main menu) |
| 5 | Internet |

Modes 3 and 4 are never recorded, and mode 0 only by Generals.

## Game options string

The slot list and the settings of the game are one line of text, the same one that is used in the LAN lobby. It consists of `key=value` pairs, each followed by `;`.

```
US=1;M=07maps/some map;MC=1A2B3C4D;MS=200000;SD=12345678;C=100;SR=0;SC=10000;O=N;S=HPlayer,0,0,TT,-1,2,1,-1,1:CE,-1,-1,-1,1:X:X:X:X:X:X:;
```

| Key | Value | Since |
|---|---|---|
| `US` | 1 if the game counts for the statistics | Zero Hour |
| `M` | Two hex digits, a bit mask of the files that belong to the map, then the map folder with `/` as separator | Generals |
| `MC` | CRC of the map, hex | Generals |
| `MS` | Size of the map file in bytes | Generals |
| `SD` | Random seed | Generals |
| `C` | CRC interval in frames, see [Consistency checks](#consistency-checks) | Generals |
| `SR` | Superweapon restriction | Zero Hour |
| `SC` | Starting cash | Zero Hour |
| `O` | `Y` if only the factions of Generals are allowed, else `N` | Zero Hour |
| `S` | The eight slots, each terminated by `:` | Generals |

The map folder starts with `maps/` for the maps of the game or `userdata/maps/` for those of the user. The `.map` file in it has the same name as the folder.

Slots:

| Text | Meaning |
|---|---|
| `H<name>,<IP>,<port>,<accepted><has map>,<color>,<faction>,<start position>,<team>,<NAT>` | A human player. The name is UTF-8, the IP is hex, the next two flags are `T` or `F` |
| `CE,<color>,<faction>,<start position>,<team>` | A computer player: `CE` easy, `CM` medium, `CH` brutal |
| `O` | Open |
| `X` | Closed |

`-1` means random for color, faction and start position, and none for the team. The faction is the index of the `PlayerTemplate` in the INI files, `-2` is an observer. An IP of 0 in the local player's slot means that the game was not played over a network.

In a campaign game of Generals no slot is occupied and the local slot is `-1`.

## Command stream

The commands follow directly after the header and continue to the end of the file. There is no count and no end marker.

| Type | Field |
|---|---|
| `uint32` | Frame on which the command is executed. Never decreases |
| `int32` | [Command](#commands) |
| `int32` | Index of the player who gave it |
| `uint8` | Number of argument groups |
| | Per group: `uint8` argument type, `uint8` count |
| | The arguments themselves, in the order of the groups |

The player index counts all players of the map, not the slots. In the examined multiplayer and skirmish games 0 is the neutral player and the players from the slots begin at 2.

| Argument type | Name | Size | Content |
|---|---|---|---|
| 0 | Integer | 4 | `int32` |
| 1 | Real | 4 | `float` |
| 2 | Boolean | 1 | `Bool` |
| 3 | Object ID | 4 | `uint32` |
| 4 | Drawable ID | 4 | `uint32` |
| 5 | Team ID | 4 | `uint32` |
| 6 | Location | 12 | `float` x, y, z |
| 7 | Pixel | 8 | `int32` x, y |
| 8 | Pixel region | 16 | `int32` x, y of both corners |
| 9 | Timestamp | 4 | `uint32` |
| 10 | Wide character | 2 | One UTF-16 character |

A group collects consecutive arguments of the same type. A location followed by an integer is `2, (6, 1), (0, 1)`. As the types are part of the file, a reader can skip commands it does not know.

The counts are bytes and computed with a byte as loop counter, so a command cannot have more than 255 arguments in total.

## Commands

The number is the value of `GameMessage::Type`. Only network messages (1001 to 1998) are recorded, and one more: `CLEAR_GAME_DATA` (27) ends the game. It is the last command of every properly finished replay.

The numbers are the same in Generals and Zero Hour. The arguments are the types found in the examined replays; "–" means none, "?" that the command does not occur in them.

| Number | Command (`MSG_...`) | Arguments |
|---|---|---|
| 27 | `CLEAR_GAME_DATA` | – |
| 1001 | `CREATE_SELECTED_GROUP` | Boolean (new group), object IDs |
| 1002 | `CREATE_SELECTED_GROUP_NO_SOUND` | Boolean, object IDs |
| 1003 | `DESTROY_SELECTED_GROUP` | Boolean |
| 1004 | `REMOVE_FROM_SELECTED_GROUP` | Object IDs |
| 1005 | `SELECTED_GROUP_COMMAND` | ? |
| 1006–1015 | `CREATE_TEAM0` to `9` | Object IDs |
| 1016–1025 | `SELECT_TEAM0` to `9` | – |
| 1026–1035 | `ADD_TEAM0` to `9` | – |
| 1036 | `DO_ATTACKSQUAD` | ? |
| 1037 | `DO_WEAPON` | Integer |
| 1038 | `DO_WEAPON_AT_LOCATION` | Integer, location, integer, object ID |
| 1039 | `DO_WEAPON_AT_OBJECT` | Integer, object ID, integer |
| 1040 | `DO_SPECIAL_POWER` | Integers, object ID |
| 1041 | `DO_SPECIAL_POWER_AT_LOCATION` | Generals: integer, location, object ID, integer, object ID. Zero Hour: a real (the angle) after the location |
| 1042 | `DO_SPECIAL_POWER_AT_OBJECT` | Integer, object ID, integer, object ID |
| 1043 | `SET_RALLY_POINT` | Object ID, location |
| 1044 | `PURCHASE_SCIENCE` | Integer |
| 1045 | `QUEUE_UPGRADE` | Object ID, integer |
| 1046 | `CANCEL_UPGRADE` | Integer |
| 1047 | `QUEUE_UNIT_CREATE` | Integers |
| 1048 | `CANCEL_UNIT_CREATE` | Integer |
| 1049 | `DOZER_CONSTRUCT` | Integer, location, real (angle) |
| 1050 | `DOZER_CONSTRUCT_LINE` | ? |
| 1051 | `DOZER_CANCEL_CONSTRUCT` | – |
| 1052 | `SELL` | – |
| 1053 | `EXIT` | Object ID |
| 1054 | `EVACUATE` | – |
| 1055 | `EXECUTE_RAILED_TRANSPORT` | ? |
| 1056 | `COMBATDROP_AT_LOCATION` | Location |
| 1057 | `COMBATDROP_AT_OBJECT` | Object ID |
| 1058 | `AREA_SELECTION` | Pixel region, rarely a drawable ID |
| 1059 | `DO_ATTACK_OBJECT` | Object ID |
| 1060 | `DO_FORCE_ATTACK_OBJECT` | Object ID |
| 1061 | `DO_FORCE_ATTACK_GROUND` | Location |
| 1062 | `GET_REPAIRED` | Object ID |
| 1063 | `GET_HEALED` | ? |
| 1064 | `DO_REPAIR` | Object ID |
| 1065 | `RESUME_CONSTRUCTION` | Object ID |
| 1066 | `ENTER` | Object IDs |
| 1067 | `DOCK` | Object ID |
| 1068 | `DO_MOVETO` | Location |
| 1069 | `DO_ATTACKMOVETO` | Location |
| 1070 | `DO_FORCEMOVETO` | ? |
| 1071 | `ADD_WAYPOINT` | Location |
| 1072 | `DO_GUARD_POSITION` | Location, integer |
| 1073 | `DO_GUARD_OBJECT` | ? |
| 1074 | `DO_STOP` | – |
| 1075 | `DO_SCATTER` | – |
| 1076 | `INTERNET_HACK` | – |
| 1077 | `DO_CHEER` | – |
| 1078 | `TOGGLE_OVERCHARGE` | – |
| 1079 | `SWITCH_WEAPONS` | Integer |
| 1080 | `CONVERT_TO_CARBOMB` | ? |
| 1081 | `CAPTUREBUILDING` | ? |
| 1082 | `DISABLEVEHICLE_HACK` | ? |
| 1083 | `STEALCASH_HACK` | ? |
| 1084 | `DISABLEBUILDING_HACK` | ? |
| 1085 | `SNIPE_VEHICLE` | ? |
| 1086 | `DO_SPECIAL_POWER_OVERRIDE_DESTINATION` | Location, integer, object ID |
| 1087 | `DO_SALVAGE` | Location |
| 1088 | `CLEAR_INGAME_POPUP_MESSAGE` | ? |
| 1089 | `PLACE_BEACON` | Location |
| 1090 | `REMOVE_BEACON` | – |
| 1091 | `SET_BEACON_TEXT` | Wide characters |
| 1092 | `SET_REPLAY_CAMERA` | Location, real, integer, pixel. The view and mouse of the recording player |
| 1093 | `SELF_DESTRUCT` | Boolean |
| 1094 | `CREATE_FORMATION` | – |
| 1095 | `LOGIC_CRC` | Integer (the CRC), Boolean |
| 1096 | `SET_MINE_CLEARING_DETAIL` | – |
| 1097 | `ENABLE_RETALIATION_MODE` | Integer, Boolean. Zero Hour only |

### Numbers in later games

BFME and BFME II inserted and removed commands in the middle of the list, so **the same number means different commands in different games**. Examples:

| Command | Generals, Zero Hour | BFME | BFME II |
|---|---|---|---|
| `CREATE_TEAM0` | 1006 | 1005 | 1006 |
| `DO_ATTACK_OBJECT` | 1059 | 1060 | 1061 |
| `DO_MOVETO` | 1068 | 1070 | 1071 |
| `SET_REPLAY_CAMERA` | 1092 | 1094 | 1095 |
| `LOGIC_CRC` | 1095 | 1097 | 1098 |
| `ENABLE_RETALIATION_MODE` | 1097 (Zero Hour) | 1121 | 1122 |

BFME II also has a separate range from 1701 on for the commands of the War of the Ring map (`LW_...`). The numbers of ROTWK were not examined.

## Consistency checks

- Every `C` frames the game computes a CRC of its state and records it as `LOGIC_CRC`. All examined replays use 100.
- During playback the game computes the same CRCs and compares them. According to a comment in the code, the message about a mismatch was disabled with patch 1.01 of Zero Hour.
- The version, build time and CRCs in the header do not prevent playback. The replay menu shows a replay of another version in a different color and asks before it is loaded. It will usually go out of sync.
- In a network game the CRC messages arrive some frames later than they were computed, and the first one is missing in the file. A tool that compares them has to take this into account.

## Header of BFME and later

| Type | Field | BFME | BFME II, ROTWK |
|---|---|---|---|
| `char[8]` | Magic | `BFMEREPL` | `BFME2RPL` |
| `time` | Start of the game | ✓ | ✓ |
| `time` | End of the game | ✓ | ✓ |
| `uint32` | Length in frames | ✓ | ✓ |
| `int32` | CRC interval of the network, written when the game goes out of sync (offset 20) | ✓ | ✓ |
| `int32` | Frame on which it went out of sync (offset 24) | ✓ | ✓ |
| `Bool` | Presumably "quit early" | ✓ | ✓ |
| `Bool[8]` | Player in this slot was disconnected | ✓ | ✓ |
| `wstring` | Name of the replay | ✓ | ✓ |
| `SYSTEMTIME` | Date of the recording | ✓ | ✓ |
| `wstring` | Version as text | ✓ | ✓ |
| `wstring` | Build time | ✓ | ✓ |
| `uint32` | Version number | ✓ | – |
| `uint32` | Presumably the CRC of the executable | ✓ | – |
| `uint32` | Presumably the CRC of the INI files | ✓ | ✓ |
| `Bool` | Unknown, a value from the global settings | ✓ | ✓ |
| `int32` | Unknown, a value from the global settings | ✓ | ✓ |
| `astring` | Game options | ✓ | ✓ |
| `astring` | Slot of the local player | ✓ | ✓ |
| `int32` | Difficulty | ✓ | ✓ |
| `int32` | Game mode | ✓ | ✓ |
| `int32` | Rank points | ✓ | ✓ |
| `int32` | Frame rate limit | ✓ | ✓ |

The command stream has the same structure and the same argument types. The keys of the game options string were not examined for these games.

BFME still uses the extension `.rep`. BFME II and ROTWK share `.BfME2Replay`, and with the shared magic only the version text tells their replays apart.

## Pitfalls

- **Replays of a crashed game** have an end time and length of 0 and no `CLEAR_GAME_DATA` at the end. The commands up to that point are intact, so the last frame number gives the length.
- **`%ws` in the header.** The original code writes the `wstring` fields with `fwprintf("%ws")`, which is specific to Microsoft's C runtime. Builds with another runtime can write the literal text `%ws` as single bytes instead. The strings are then lost and the alignment of a strict reader with them.
- **The desync flag** describes the recording, not the playback.
- **Generals or Zero Hour?** The magic is the same. The keys `US`, `SR`, `SC` and `O` in the game options only exist in Zero Hour.
- **Object IDs** are assigned while the game runs. Without simulating the game they cannot be resolved to a unit type.

## Support in this repository

The games here record and play the format of Generals and Zero Hour. Each game only plays its own replays. Those of BFME and later are rejected because of the magic.

`-replayCheck <file.rep>` plays a replay without user interaction and reports the first CRC mismatch. `-replayContinue` prints all CRCs instead. [replay-check.sh](../docker/vc6/replay-check.sh) runs this for a folder of replays.

| Part | Code |
|---|---|
| Header, command stream, playback | [Recorder.cpp](../Common/GameEngine/Source/Common/Recorder.cpp) |
| Command numbers, argument types | [MessageStream.h](../GeneralsMD/Code/GameEngine/Include/Common/MessageStream.h) |
| Execution of the commands | [GameLogicDispatch.cpp](../GeneralsMD/Code/GameEngine/Source/GameLogic/System/GameLogicDispatch.cpp) |
| Game options string | [GameInfo.cpp](../GeneralsMD/Code/GameEngine/Source/GameNetwork/GameInfo.cpp) |
| Replay menu | [ReplayMenu.cpp](../Common/GameEngine/Source/GameClient/GUI/GUICallbacks/Menus/ReplayMenu.cpp) |

The links go to the Zero Hour version where the games have separate files.
