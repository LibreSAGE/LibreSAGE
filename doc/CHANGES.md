# Changes to Generals and Zero Hour

What Generals and Zero Hour do differently here than in EA's release of the source code, as far as players and modders can notice it. Changes that only concern the structure of the code or the build are not listed; the commit messages have the details.

The simulation must not change: the VC6 build has to play replays of the retail games to their end without a mismatch. Fixes that touch the simulation were checked against such replays. For the builds of other compilers, see [Platforms](#platforms).

Unless noted, a change applies to both games.

- [For mods](#for-mods)
- [Command line](#command-line)
- [Start and system](#start-and-system)
- [Replays](#replays)
- [Multiplayer](#multiplayer)
- [Crashes and wrong behavior](#crashes-and-wrong-behavior)
- [Platforms](#platforms)

## For mods

These came with the support for The Battle for Middle-earth, which shares the code. The files of the retail games do not use them, and the retail games cannot read mods that do.

- **Fonts in archives.** The fonts that `LocalFontFile` names in `Language.ini` can be in a `.big` file. The game writes them to temporary files, because Windows only loads fonts from files, and deletes these when it ends. Font files next to the game work as before.
- **Fonts are private.** Other programs no longer see these fonts while the game runs, unless the game's files do not contain the font and Windows has to find it.
- **Tabs in INI files.** The Debug and Internal builds no longer complain about them. Release builds always read a tab as a space.
- **Macros in INI files.** After `#define NAME value`, NAME can be written where a number or a Yes/No is expected, also in files that are loaded later.
- **`BIG4` archives.** Archives can begin with `BIG4` as well as with `BIGF`. Otherwise they are the same.

## Command line

| Option | Meaning |
|---|---|
| `-dir <folder>` | The folder with the data of the game, instead of the folder of the program. WorldBuilder has it too |
| `-basedir <folder>` | Zero Hour: the folder of the original Generals, instead of the one in the registry. WorldBuilder has it too |
| `-replayCheck <file.rep>` | Plays a replay as fast as possible and ends. The exit code is 0 if it stayed in sync, 1 after a mismatch and 2 if it could not be played |
| `-replayContinue` | Prints the checksums of the game logic and plays on after a mismatch |

## Start and system

- No CD is needed.
- Zero Hour's launcher protection is off, as in the retail release. With it, the game destroyed itself at frame 1024.
- The fonts need Windows 2000 or later.
- Computers with 2 GB of memory and more are recognized in builds of current compilers. Before, the legal page could stay for 4 seconds, and trees and full textures could be off.
- The left Alt key no longer halts the game, and Alt+Tab no longer resets the graphics device.
- Resolutions that are not supported or not in the list of the options menu are handled.
- Folders with a dot in their name work.
- Screenshots are correct for every width.

## Replays

- A replay that is given on the command line is played. Before, the game recorded a new one instead.
- Replays of multiplayer games no longer report a mismatch that is none: the checksums were compared one step off.
- Replays of a skirmish that was restarted stay in sync.

[REPLAY.md](REPLAY.md) describes the format, which has not changed.

## Multiplayer

- Several causes for games that go out of sync are fixed, such as values that were not initialized or were kept from the game before.
- Packets are checked before they are used. Before, another computer could make the game read and write outside of its buffers.
- Games with a checksum interval of 0 are refused, because they crashed the game.
- The code uses the GameSpy SDK 2.x, as the version of the retail games was never released.

## Crashes and wrong behavior

About 50 fixes for crashes, endless loops and memory errors come from [TheSuperHackers/GeneralsGameCode](https://github.com/TheSuperHackers/GeneralsGameCode). They concern, among others:

- units inside of transports, tunnels and other containers that are destroyed,
- pathfinding late in a match,
- scripts, groups and state machines that are deleted while they run,
- beacons, and players who have left,
- long list boxes, and windows that are closed below others,
- very many shadows, trees or sorted triangles.

Commits `6d27ec6f`, `6076e9f4`, `5ec7c855` and `ea41a7a2` list them with the numbers of the pull requests.

Further fixes:

- `ParentFireBoneOnTurret` is read as a Yes/No. It was read as a text, which overwrote the values after it.
- Generals has the memory pools that code from Zero Hour needs.
- A map in `MapCache.ini` without a start or camera position gets the position 0. It was random, as the memory was not initialised.

## Platforms

- **Compilers:** the games build with Visual C++ 6.0, as the original did, and with Visual Studio 2026, GCC and Clang.
- **64-bit programs** for Windows and Linux.
- **Linux**, without the embedded browser.
- **Replacements for libraries:** `RTS_SDL3.exe` uses SDL3 for the window and the input. It can also use DXVK for the graphics, miniaudio for the sound, and FFmpeg for the videos. `RTS.exe` still uses Win32 and DirectInput.

**Replays and network games:** only the VC6 build is tested to stay in sync with the retail games. Replays of the retail games go out of sync in `RTS_SDL3`.

[BUILDING.md](BUILDING.md) describes the builds and their options.
