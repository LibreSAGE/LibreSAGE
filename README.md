
# Command & Conquer Generals (inc. Zero Hour) Source Code

This repository includes source code for Command & Conquer Generals, and its expansion pack Zero Hour. This release provides support to the Steam Workshop for both games ([C&C Generals](https://steamcommunity.com/workshop/browse/?appid=2229870) and [C&C Generals - Zero Hour](https://steamcommunity.com/workshop/browse/?appid=2732960)).


## Dependencies

EA could not release several third-party libraries the games use. The build gets replacements for them from [vcpkg](https://vcpkg.io) (manifest mode, `vcpkg.json`). The ports come from [feliwir/vcpkg-registry](https://github.com/feliwir/vcpkg-registry); vcpkg's own registry only provides its CMake helper ports. `vcpkg-configuration.json` pins both by commit.

Each port is found with `find_package(<port> CONFIG REQUIRED)` and names its targets `<port>::<library>` (zlib keeps CMake's `ZLIB::ZLIB`).

[![min-dx8-sdk](https://img.shields.io/badge/vcpkg-min--dx8--sdk-blue)](https://github.com/feliwir/vcpkg-registry/tree/main/ports/min-dx8-sdk)
[![stlport](https://img.shields.io/badge/vcpkg-stlport-blue)](https://github.com/feliwir/vcpkg-registry/tree/main/ports/stlport)
[![zlib](https://img.shields.io/badge/vcpkg-zlib-blue)](https://github.com/feliwir/vcpkg-registry/tree/main/ports/zlib)
[![lzhl](https://img.shields.io/badge/vcpkg-lzhl-blue)](https://github.com/feliwir/vcpkg-registry/tree/main/ports/lzhl)
[![gamespy-sdk](https://img.shields.io/badge/vcpkg-gamespy--sdk-blue)](https://github.com/feliwir/vcpkg-registry/tree/main/ports/gamespy-sdk)
[![miles-sdk-stub](https://img.shields.io/badge/vcpkg-miles--sdk--stub-blue)](https://github.com/feliwir/vcpkg-registry/tree/main/ports/miles-sdk-stub)
[![bink-sdk-stub](https://img.shields.io/badge/vcpkg-bink--sdk--stub-blue)](https://github.com/feliwir/vcpkg-registry/tree/main/ports/bink-sdk-stub)
[![nbench](https://img.shields.io/badge/vcpkg-nbench-blue)](https://github.com/feliwir/vcpkg-registry/tree/main/ports/nbench)
[![nvasm-stub](https://img.shields.io/badge/vcpkg-nvasm--stub-blue)](https://github.com/feliwir/vcpkg-registry/tree/main/ports/nvasm-stub)
[![safedisc-stub](https://img.shields.io/badge/vcpkg-safedisc--stub-blue)](https://github.com/feliwir/vcpkg-registry/tree/main/ports/safedisc-stub)
[![vc6-dbghelp](https://img.shields.io/badge/vcpkg-vc6--dbghelp-blue)](https://github.com/feliwir/vcpkg-registry/tree/main/ports/vc6-dbghelp)

Resources the tools and Generals' `RTS.RC` embed but EA did not release (Autorun and patchgrabber bitmaps, cursor and sound, Generals' `Install_Final.bmp`) are replaced by placeholders in `resources/placeholders/`. The game loads the real splash screen from the install folder. The 3ds Max 4 SDK and Miles' Asimp3 are not needed: the 3ds Max plugins are not built.


## Compiling

To use the compiled binaries, you must own the game. The C&C Ultimate Collection is available for purchase on [EA App](https://www.ea.com/en-gb/games/command-and-conquer/command-and-conquer-the-ultimate-collection/buy/pc) or [Steam](https://store.steampowered.com/bundle/39394/Command__Conquer_The_Ultimate_Collection/).

The games and tools build with CMake (`CMakeLists.txt`, presets in `CMakePresets.json`). Two Docker images run the Windows compilers under Wine on Linux:

- `docker/vc6`: Visual C++ 6.0 SP6, the compiler of Generals patch 1.08 and Zero Hour patch 1.04 (preset `vc6`). Replays recorded with the retail games stay in sync with these builds. See [docker/vc6/README.md](docker/vc6/README.md).
- `docker/msvc`: Visual Studio 2026, 32-bit (preset `msvc`). See [docker/msvc/README.md](docker/msvc/README.md).

```sh
docker/vc6/build.sh     # -> build/vc6/GeneralsMD/Code/Run/RTS.exe and build/vc6/Generals/Code/Run/RTS.exe
docker/msvc/build.sh    # -> build/msvc/...
```

The tools are in `Common/Tools`. Those that do not depend on a game are built once, into `Common/Run` of the build folder; the others (WorldBuilder, GUIEdit, ImagePacker, MapCacheBuilder, ParticleEditor, Launcher, Autorun, patchgrabber) once per game, into its `Run` folder.

The presets use vcpkg's toolchain file, so outside the images `VCPKG_ROOT` must name a vcpkg checkout that contains the builtin baseline of `vcpkg-configuration.json`.

On Linux, the presets `linux-x64`, `linux-x64-debug` and `linux-x64-internal` build 64-bit with the host compiler (GCC or Clang): both games (`RTS_SDL3`, in the `Run` folder of each game) and the console tools (Compress, CRCDiff, assetcull, timingTest, versionUpdate, buildVersionUpdate, mangler, matchbot; in `Common/Run`):

```sh
cmake --preset linux-x64 && cmake --build build/linux-x64
```

The Linux presets use DXVK, SDL3, FreeType and fontconfig (`RTS_DXVK`, `RTS_SDL3`, `RTS_FREETYPE`, `RTS_FONTCONFIG`). The text of the game is UTF-16, but `wchar_t` is wider there: they use the `UChar` of ICU instead (`RTS_ICU`). Some of their vcpkg ports need packages from the system; on Debian and Ubuntu:

```sh
sudo apt install ninja-build autoconf autoconf-archive automake libtool libltdl-dev glslang-tools nasm \
  libx11-dev libxext-dev libwayland-dev libxkbcommon-dev libegl1-mesa-dev libibus-1.0-dev libvulkan-dev
```

Install the X11 and Wayland headers before the first build: without them vcpkg builds, and caches, an SDL3 that cannot open windows.

To find bugs at run time, `linux-x64-asan` builds with AddressSanitizer and `linux-x64-ubsan` with UndefinedBehaviorSanitizer (CMake options `RTS_ASAN` and `RTS_UBSAN`, for GCC and Clang; they can be combined). With AddressSanitizer, the memory pools of the game take each block from its heap. Both can go on after an error:

```sh
cmake --preset linux-x64-asan && cmake --build build/linux-x64-asan
ASAN_OPTIONS=halt_on_error=0 <repository>/build/linux-x64-asan/GeneralsMD/Code/Run/RTS_SDL3 -win       # in the folder of the game
UBSAN_OPTIONS=print_stacktrace=1 <repository>/build/linux-x64-ubsan/GeneralsMD/Code/Run/RTS_SDL3 -win
```

On Windows, the presets `windows-x86`, `windows-x86-debug` and `windows-x86-internal` build with Visual Studio 2026 from a Developer Command Prompt for x86.

With `RTS_SDL3` (on in the `msvc` and `windows-x86` presets) each game is also built as `RTS_SDL3.exe`, next to `RTS.exe`: the same engine with the window, the input and the files of SDL3 (`Common/Main/SDL3Main.cpp` and the `SDL3Device` of each game) instead of Win32 and DirectInput. On Linux it is the only one, without the embedded browser. Replays of the 32-bit game go out of sync in it.

Miles and Bink exist only for 32-bit Windows. Instead of them, `RTS_SDL3.exe` can use [miniaudio](https://miniaud.io) for the sound (`RTS_MINIAUDIO`) and FFmpeg for the videos (`RTS_FFMPEG`). Both are on in the Linux presets and off in the others.

The code tells the platforms apart with `_WINDOWS` (Windows) and `_UNIX` (every Unix system), which the build defines.

## Tests

Unit tests with [GoogleTest](https://github.com/google/googletest) live in `Common/Tests`. Those that need the engine are built once per game, by `Generals/Code/Tests` and `GeneralsMD/Code/Tests`. They cover the parts that are portable already: `BaseType.h` and the compatibility headers, the compression codecs, helpers of the console tools, and the loaders of maps and models. The `linux-x64`, `windows-x86` and `msvc` presets build them (CMake option `RTS_BUILD_TESTS`, vcpkg manifest feature `tests`); VC6 does not, as GoogleTest needs C++17.

```sh
ctest --preset linux-x64
RUN_TESTS=1 docker/msvc/build.sh    # runs them under Wine
```

The data of the games is not in the repository. With the folders of the games in `RTS_TEST_GENERALS` and `RTS_TEST_ZEROHOUR`, the tests also load all of their maps and models (`asset_test.cpp`):

```sh
RTS_TEST_GENERALS=<folder of Generals> RTS_TEST_ZEROHOUR=<folder of Zero Hour> ctest --preset linux-x64
```

GitHub Actions (`.github/workflows/ci.yml`) builds with GCC on Linux, Visual Studio 2026 on Windows and VC6 in its Docker image, and runs the tests of the first two, with the maps and models of the games if it has access to them.


## Known Issues

Windows has a policy where executables that contain words “version”, “update” or “install” in their filename will require UAC Elevation to run. This will affect “versionUpdate” and “buildVersionUpdate” projects from running as post-build events. Renaming the output binary name for these projects to not include these words should resolve the issue for you.


## Contributing

This repository will not be accepting contributions (pull requests, issues, etc). If you wish to create changes to the source code and encourage collaboration, please create a fork of the repository under your GitHub user/organization space.


## Support

This repository is for preservation purposes only and is archived without support. 


## License

This repository and its contents are licensed under the GPL v3 license, with additional terms applied. Please see [LICENSE.md](LICENSE.md) for details.
