# The Battle for Middle-earth: source layout

The folders for the source code that only The Battle for Middle-earth (BFME1) needs, laid out like the original as far as the shipped programs reveal it. There is no code here yet, only the build files.

## Build

The CMake option `RTS_BUILD_BFME` (off by default) compiles `Common/GameEngine` and `Common/GameEngineDevice` for BFME, with `RTS_GAME_BFME` defined:

```sh
cmake --preset linux-x64-debug -DRTS_BUILD_BFME=ON
cmake --build build/linux-x64-debug --target b_gameengine b_gameenginedevice b_sdl3device
```

These are libraries; there is no program yet. About 65 source files that they call are still in `Generals` and `GeneralsMD`, such as `Object.cpp` and `AIStates.cpp`. They move to `Common` when BFME needs them. Nothing is copied into this folder: a file is either shared or new.

Of the modules that Zero Hour added, BFME registers only `ModelConditionUpgrade`, the only one that is known to be in it.

[FILES.csv](FILES.csv) lists the 917 known source files and where their counterparts are in this repository.

## What is not here

`Code` leaves out what BFME shares with Generals and Zero Hour. A folder is missing if

- its library is in `Common` already: `Apt`, `WWVegas`,
- its library is planned to move to `Common`: `debug`, `file`, `geometry`, `ini`, `memorypool`, `string`, `subsystem`, `VideoPlayer`, `xfer`,
- all its known files are in `Common` already, such as `GameClient/GUI/Gadget` and `GameLogic/Object/Die`,
- it is the GameSpy SDK, which comes from vcpkg,
- it is `fesl`, EA's library for its online service. `worldbuilder.exe` names 18 of its files, but they come from another project and are not in FILES.csv.

The column `belongs_in` of FILES.csv says it for each file: 362 `BFME`, 532 `Common`, 23 `vcpkg`. It goes by names and folders; whether BFME's version of a file can really be shared is not known. A folder that is here can also have known files that belong in `Common`.

## Where the layout comes from

Only from source paths that EA's compiler left in the programs:

- `worldbuilder.exe` of BFME1, built from `F:/Projects/LordOfTheRings/Staging/Code`
- `lotrbfme.exe`, built from `F:/bfme/Code` and `Z:/LOTR/Code`

Names from decompilation projects are not used.

A path is in a program only if the file uses an assertion, a memory pool or something similar. So the list is incomplete: **a missing file or folder does not mean that BFME did not have it.** The entry point (`Main`), `Win32Device` and `VideoDevice` left no paths and are not listed, although the game must have had something in their place.

The programs mix upper and lower case (`Gui` and `GUI`, `Ai` and `AI`). Names that Generals also has are spelled as in this repository.

## Apt

`Common/Libraries/{Include,Source}/Apt` is the library that plays the user interface, made with Flash. BFME's version was never released. This one is EA's later version 3.02.02, reduced to what BFME uses, in BFME's folders. 51 of the 57 known files are there. The others have no counterpart in 3.02.02: `_AptValuePtrArray.h`, `AptCharacterInstSprite.cpp`, `AptInput.cpp`, `AptFloat.inl`, `AptInteger.inl` and `StringPool.inl`. Files that BFME does not name are kept from 3.02.02, except for `AptFileConvert`, which is new: it converts the movies for 64-bit programs.

The side of the game (`AptPlayer.cpp`, `W3DAptAux.cpp`, `W3DAptRenderer.cpp`, ...) is not there yet.

## Compared with Generals and Zero Hour

"Same path" and "moved" compare file names with EA's original release of both games, not contents. "New" means that neither game has a file of that name; it can still be renamed or split code. The GameSpy files count as new only because EA's release does not include that SDK.

| Original folder in `Code` | Same path | Moved | New |
|---|---|---|---|
| `GameEngine/Source/Common` | 49 | 11 | 21 |
| `GameEngine/Source/GameClient` | 84 | 4 | 102 |
| `GameEngine/Source/GameLogic` | 99 | 12 | 113 |
| `GameEngine/Source/GameNetwork` | 34 | 1 | 0 |
| `GameEngineDevice/Source/MilesAudioDevice` | 1 | 2 | 4 |
| `GameEngineDevice/Source/W3DDevice` | 27 | 9 | 25 |
| `Libraries/Include/Apt` | 0 | 0 | 6 |
| `Libraries/Source/Apt` | 0 | 0 | 51 |
| `Libraries/Source/assetmanager` | 0 | 0 | 5 |
| `Libraries/Source/collisionmanager` | 0 | 0 | 3 |
| `Libraries/Source/debug` | 4 | 0 | 0 |
| `Libraries/Source/file` | 0 | 9 | 1 |
| `Libraries/Source/GameSpy` | 0 | 0 | 23 |
| `Libraries/Source/geometry` | 0 | 1 | 0 |
| `Libraries/Source/ini` | 0 | 1 | 0 |
| `Libraries/Source/math` | 0 | 0 | 4 |
| `Libraries/Source/memorypool` | 0 | 0 | 2 |
| `Libraries/Source/partitionmanager` | 0 | 0 | 4 |
| `Libraries/Source/shroudmanager` | 0 | 0 | 6 |
| `Libraries/Source/string` | 0 | 0 | 2 |
| `Libraries/Source/subsystem` | 0 | 1 | 1 |
| `Libraries/Source/sys_util` | 0 | 0 | 1 |
| `Libraries/Source/taintmanager` | 0 | 0 | 1 |
| `Libraries/Source/templates` | 0 | 0 | 4 |
| `Libraries/Source/VideoPlayer` | 0 | 1 | 2 |
| `Libraries/Source/WWVegas` | 103 | 0 | 15 |
| `Libraries/Source/xfer` | 0 | 3 | 3 |
| `Tools/WorldBuilder` | 49 | 2 | 11 |
| **Total** | **450** | **57** | **410** |

The main differences:

- **Headers are next to their sources.** All 49 known headers and inline files of `GameEngine` and `GameEngineDevice` are in `Source`, none in `Include`: `Include/Common/Player.h` became `Source/Common/RTS/Player.h`.
- **Engine parts became libraries.** Files, INI, Xfer, geometry, subsystems and the video player moved from `GameEngine` to `Libraries/Source`.
- **Probably split or replaced**, judging by the names only: `AIPathfind.cpp` (`GameLogic/Pathfinder`), `PartitionManager.cpp` (`partitionmanager`, `shroudmanager`, `collisionmanager`), `GameMemory.cpp` (`memorypool`), `AsciiString.cpp` and `UnicodeString.cpp` (`string`), `ParticleSys.cpp` (`FXParticleSystem`).
- **New in BFME:** Apt (the user interface), `LivingWorld` (the campaign map), `HordeContain`, `WeaponEffects`, `LargeGroupAudio`, `assetmanager`, `taintmanager`, `W3DShader`.
- **Based on Zero Hour code, at least in part.** 15 files exist in Zero Hour but not in Generals, such as `AIGuardRetaliate.cpp` and `W3DPropBuffer.cpp`. None exists only in Generals.

Of the 509 files with a counterpart, 449 are in `Common` here; the other 60 are still in `Generals` or `GeneralsMD`.

## Columns of FILES.csv

| Column | Meaning |
|---|---|
| `bfme_path` | Path in BFME |
| `seen_in` | `wb` (WorldBuilder), `game`, or both |
| `status` | `same path`, `moved` or `new`, as above |
| `also_in` | `G` (Generals), `ZH` (Zero Hour) |
| `path_in_generals` | For moved files: the path in EA's release, below `Code` |
| `path_in_this_repo` | Where the counterpart is now |
| `belongs_in` | `BFME`, `Common` (there already or planned) or `vcpkg` |
