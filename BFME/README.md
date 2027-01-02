# The Battle for Middle-earth: source layout

The source code that only The Battle for Middle-earth (BFME1) needs, laid out like the original as far as the shipped programs reveal it. Most folders still hold only the build files.

## Build

The CMake option `RTS_BUILD_BFME` (off by default) builds a program for BFME, with `RTS_GAME_BFME` defined:

```sh
cmake --preset windows-x64 -DRTS_BUILD_BFME=ON
cmake --build build/windows-x64 --target b_rts_sdl3
build/windows-x64/BFME/Code/Run/RTS_SDL3.exe -win -dir <folder of the game>
```

So far it has been built and run only for 64-bit Windows. It compiles `Common/GameEngine` and `Common/GameEngineDevice` for BFME, and about 65 source files from their place in `GeneralsMD`, such as `Object.cpp` and `AIStates.cpp`. They move to `Common` when BFME needs changes in them. Nothing is copied: a file is either shared or new.

Of the modules that Zero Hour added, BFME registers only `ModelConditionUpgrade`, the only one that is known to be in it.

[FILES.csv](FILES.csv) lists the 917 known source files and where their counterparts are in this repository.

## How far the program starts

`GameEngine.cpp` starts the subsystems in the order of the original. As in the original, `Data\INI\Default\SubsystemLegend.ini` says which files each of them loads.

It loads `GameData.ini`, `GameLOD.ini`, `GameLODPresets.ini`, `Water.ini`, `Environment.ini`, `Language.ini`, the texts (`Lotr.csf`), the sounds (`AudioSettings.ini` to `MiscAudio.ini`), the sciences, upgrades, multiplayer settings, terrains, roads, ranks, kinds of computer players, `PlayerTemplate.ini`, `FXParticleSystem.ini`, `FXList.ini`, `Weapon.ini`, `ObjectCreationList.ini`, `Locomotor.ini`, `SpecialPower.ini`, `DamageFX.ini`, `Armor.ini`, `Weather.ini`, all objects, and everything that the user interface needs, such as `Mouse.ini`, `WindowTransitions.ini`, `InGameUI.ini`, `CommandButton.ini`, `CommandSet.ini`, `Eva.ini` and `Video.ini`, then `AIData.ini`, `Crate.ini`, `CommandMap.ini` and the list of the maps (`MapCache.ini`). With that the start is complete, except for the missing subsystems. The program then **stops with an error message when it loads the map behind the main menu**, as it cannot read the maps of The Battle for Middle-earth yet. Nothing is shown before that but an empty window. Many values are read but not used yet; the comments at the members say so.

Differences to Zero Hour that are done:

- Most archives begin with `BIG4` instead of `BIGF`.
- `#define NAME value` in INI files. NAME then stands for a number or a Yes/No.
- The files of a language are in `Lang\<language>` instead of `Data\<language>`.
- The fonts are in `data.big`. As in the original, they are loaded from temporary files. `SachaWynter` is not found yet: `FontSubstitution.ini`, which is not read, says that it is `SachaWynterTight`.
- The user's files are in the folder `UserDataLeafName` of `GameData.ini`, in the application data folder (`%APPDATA%`) instead of the documents.
- Five static and five dynamic levels of detail, and two for the sound.
- Sciences with alternative prerequisites (`OR`), and up to 192 upgrades instead of 128.
- Streamed sound effects (`StreamedSound`) and ambient streams, with their own folder. Nothing uses the sliders, the reverb and `PlayPercent` of the sounds yet, nor the sounds of large groups (`LargeGroupAudio.ini`).
- A new particle system (`FXParticleSystem`), made of modules: one for the colors, one that draws and so on. So far it is only read: all 25 modules, but nothing creates particles from them, and the effects do not find them. Zero Hour's particle system is still there, without any systems, because the shared code uses it.
- Nine new kinds of effects in `FXList.ini`, such as `DynamicDecal`, `TintDrawable` and `BuffNugget`, and new fields for the others. They are only read: the new kinds do nothing, and filters such as `ObjectFilter` and `RequiredSourceModelConditions` are ignored.
- Weapons are made of nuggets, such as `DamageNugget`, `ProjectileNugget` and `MetaImpactNugget`, instead of fields like `PrimaryDamage`. They are only read, as are the new fields, so weapons do no damage yet.
- New fields and dispositions in `ObjectCreationList.ini`, such as `BUILDING_CHUNKS` and `VelocityScale`. They are only read. `DispositionIntensity` is a speed per second.
- New fields for the locomotors, and other units for some known ones: `Acceleration` and `Braking` are times, and `MinSpeed`, `MinTurnSpeed`, `SpeedDamaged`, `Lift` and `LiftDamaged` are percentages. They are only read, so nothing can move yet.
- 85 new special powers. They are only read, as are `LightPointCost` and `PalantirMovie`.
- 15 new damage types, such as `SLASH`, and `DamageScalar` for the armor. The effects of damage (`DamageFX.ini`) have 16 types of their own, such as `GOOD_ARROW_PIERCE`. They are only read.
- 85 new fields and 81 new sounds for the objects, and 96 new values of `KindOf`. An object can consist of several shapes (`AdditionalGeometry`) and has contact points, a weapon set can be limited with `OnlyAgainst`, and the block `LocomotorSet` replaces the field `Locomotor`. All of this is only read, so objects still collide with their first shape alone. Most new modules of the objects are not known yet.
- Seven new modules that draw: `W3DScriptedModelDraw`, which most objects use, `W3DHordeModelDraw`, `W3DQuadrupedDraw`, `W3DFloorDraw`, `W3DLightDraw`, `W3DBuffDraw` and `W3DStreakDraw`. The ones for trucks, tanks and supplies build on the first, and there are 197 new model conditions. They are only read: animations, scripts (`BeginScript`) and effects of an animation do nothing.
- Seven new bodies, such as `RespawnBody` for heroes and `DelayedDeathBody` for the Mumakil, and 16 new fields of `ActiveBody`. They are only read, so all of them take damage and die like an `ActiveBody`. Without `InitialHealth` an object starts with full health.
- `ClientBehavior`, a new type of module, with four modules for sounds: footsteps and the like in animations, and other voices depending on conditions, upgrades or chance. They are only read, and nothing creates them yet.
- 16 new modules for upgrades, creation, death, damage and collisions, such as `GeometryUpgrade` for gates and `AODCrushCollide` for the army of the dead, and the new fields of the known ones, such as `UpgradeTexture` and, for walls, `RubbleNeighbor`. They are only read, except for `ArmorSetFlag` of `ArmorUpgrade`, which chooses the armor.
- 50 behaviors and updates, such as `RespawnUpdate` for heroes and `GateOpenAndCloseBehavior` for gates, and the new fields of the known ones, such as `DeathDecal` of `SlowDeathBehavior`. They are only read. `EmotionNugget` is read where `EmotionTrackerUpdate` overrides one, but not yet as a block of its own.
- Six new AI modules, such as `HordeAIUpdate` and `GiantBirdAIUpdate`, and the new fields of the known ones, such as `AttackPriority`, `AILuaEventsList` and, for workers, `HarvestTrees`. They are only read, so all but `FoundationAIUpdate` behave like an `AIUpdateInterface`.
- 36 new special powers and abilities, such as `GiveUpgradeUpdate` and `TaintSpecialPower`, `SpecialPowerModule` as a module of its own, and the new fields of the known ones, such as `AttributeModifier`. They are only read, so the powers recharge without an effect.
- The hordes and castles: `HordeContain`, `SiegeEngineContain`, `CastleBehavior` and eight other modules, `RiderChangeContain` of Zero Hour, and the new fields of `OpenContain` and `TransportContain`. They are only read: units of a horde are inside of it as in a transport, and castles do not unpack.
- Cursors: ten new ones, and `.cur` files besides `.ani`.
- Window transitions have a block `Transition` of their own instead of `Style`, and four new styles: `SOUNDFADE`, `IMAGEFADE`, `IMAGECROSSFADE` and `FREEZE_POST_LOAD_SOUNDS`. The new styles do nothing, and the frames and colors of the block are only read.
- The user interface: new fields of `InGameUI`, 31 radius cursors, 36 fields, 13 options and 25 commands of the buttons, and sets of up to 20 buttons. Buttons can have several texts, images and sounds, one for each state, of which only the first is used. The rest is only read. The window for the sciences is that of Generals, with fewer buttons than in Zero Hour. The original shows its interface with Apt, which is not connected yet.
- The announcements (`Eva.ini`) have names instead of a fixed list, 17 of which the code knows. They are only read, as are the kinds of weather (`WeatherData`), the lightning and the rain of a spell in `Weather.ini`, and the volume of the videos.
- `DebugCommandMap`, the keys of the debug builds. The original reads and ignores them. Here those that Zero Hour's debug builds have work.
- New fields of `AIData.ini`, such as `FormationColumns` and `MeleeApproachDist`, and its block `AttackPriority`, which says what a unit attacks first. They are only read, except for `MaxRetaliateDistance` and `RetaliateFriendsRadius`, new names for known fields.
- The list of the maps has descriptions, `isScenarioMP`, and who can play at which position (`PlayerPosition`). They are only read and written back. The names of the maps are labels, which are not looked up yet.
- Maps: [MAP.md](../doc/MAP.md#support-in-this-repository) lists what is read, skipped, and read but not used. There are 141 script actions and 47 conditions that Zero Hour does not have. They do nothing yet.
- `ChildObject`, an object that starts as a copy of another one. Unlike with `ObjectReskin`, it can change every field. It keeps the modules of its parent, and a module with the same tag replaces the parent's.

Subsystems that are missing are listed in a comment in `GameEngine.cpp`.

The original has 96 kinds of INI blocks, not counting those inside other blocks. Compared with the fields that its data uses:

- **70 have no known gap**, but the comparison does not see inside blocks such as `Object` and its modules, nor unknown values of known fields.
- **24 are unknown:**
  - Campaign map: `LivingWorldAnimObject`, `LivingWorldArmyIcon`, `LivingWorldCampaign`, `LivingWorldMapInfo`, `LivingWorldObject`, `LivingWorldPlayerArmy`, `LivingWorldRegionCampaign`, `LivingWorldSound`
  - Objects and rules: `AerialPathfindNoFlyZone`, `EmotionNugget`, `ExperienceLevel`, `ExperienceScalarTable`, `FactionVictoryData`, `HouseColor`, `LightPointLevel`, `ModifierList`, `VictorySystemData`
  - Display and input: `BannerType`, `BannerUI`, `CloudBreakEffect`, `FontDefaultSettings`, `FontSubstitution`, `OptionGroup`, `WaterTextureList`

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

A path is in a program only if the file uses an assertion, a memory pool or something similar. So the list is incomplete: **a missing file or folder does not mean that BFME did not have it.** The entry point (`Main`), `Win32Device` and `VideoDevice` left no paths and are not listed, although the game must have had something in their place. `Code/Main` is here because Generals and Zero Hour have it.

The programs mix upper and lower case (`Gui` and `GUI`, `Ai` and `AI`). Names that Generals also has are spelled as in this repository.

## Apt

`Common/Libraries/{Include,Source}/Apt` is the library that plays the user interface, made with Flash. BFME's version was never released. This one is EA's later version 3.02.02, reduced to what BFME uses, in BFME's folders. 51 of the 57 known files are there. The others have no counterpart in 3.02.02: `_AptValuePtrArray.h`, `AptCharacterInstSprite.cpp`, `AptInput.cpp`, `AptFloat.inl`, `AptInteger.inl` and `StringPool.inl`. Files that BFME does not name are kept from 3.02.02, except for `AptFileConvert`, which is new: it converts the movies for 64-bit programs.

The side of the game has begun: `AptPlayer.cpp` loads the movies and connects them with the game, `W3DAptAux.cpp` and `W3DAptRenderer.cpp` draw them, and `AptUtils.cpp` has what all movies can call. The first screens are `AptQuitMenu.cpp`, `AptMainMenu.cpp`, `AptMessageBox.cpp` and `AptGuiFX.cpp` (tooltips, end of the game). The game does not create the player yet, so none of them is visible in it. Input (`AptTranslator.cpp`), windows (`AptMovieGameWindow.cpp`) and the other screens are missing.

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

Of the 509 files with a counterpart, 450 are in `Common` here; the other 59 are still in `Generals` or `GeneralsMD`.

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
