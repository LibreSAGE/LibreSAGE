# Building and testing

The games and tools build with CMake (`CMakeLists.txt`, presets in `CMakePresets.json`).

The tools are in `Common/Tools`. Those that do not depend on a game are built once, into `Common/Run` of the build folder; the others (WorldBuilder, GUIEdit, ImagePacker, MapCacheBuilder, ParticleEditor, Launcher, Autorun, patchgrabber) once per game, into its `Run` folder.

The presets use vcpkg's toolchain file, so `VCPKG_ROOT` must name a vcpkg checkout that contains the builtin baseline of `vcpkg-configuration.json`.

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

On Windows, the presets `windows-x86`, `windows-x86-debug` and `windows-x86-internal` build with Visual Studio 2026 from a Developer Command Prompt for x86:

```bat
cmake --preset windows-x86
cmake --build --preset windows-x86
```

With `RTS_SDL3` (on in the `windows-x86` presets) each game is also built as `RTS_SDL3.exe`, next to `RTS.exe`: the same engine with the window, the input and the files of SDL3 (`Common/Main/SDL3Main.cpp` and the `SDL3Device` of each game) instead of Win32 and DirectInput. On Linux it is the only one, without the embedded browser. Replays of the 32-bit game go out of sync in it.

Miles and Bink exist only for 32-bit Windows. Instead of them, `RTS_SDL3.exe` can use [miniaudio](https://miniaud.io) for the sound (`RTS_MINIAUDIO`) and FFmpeg for the videos (`RTS_FFMPEG`). Both are on in the Linux presets and off in the others.

The code tells the platforms apart with `_WINDOWS` (Windows) and `_UNIX` (every Unix system), which the build defines.

## Dependencies

EA could not release several third-party libraries the games use. The build gets replacements for them from [vcpkg](https://vcpkg.io) (manifest mode, `vcpkg.json`). The ports listed in `vcpkg-configuration.json` come from [feliwir/vcpkg-registry](https://github.com/feliwir/vcpkg-registry), the others (FFmpeg, fontconfig, FreeType, GoogleTest, ICU, SDL3) from vcpkg's own registry. The file pins both by commit; after changing a pin, update the version badges in the [README](../README.md).

Each replacement port is found with `find_package(<port> CONFIG REQUIRED)` and names its targets `<port>::<library>` (zlib keeps CMake's `ZLIB::ZLIB`).

Resources the tools and Generals' `RTS.RC` embed but EA did not release (Autorun and patchgrabber bitmaps, cursor and sound, Generals' `Install_Final.bmp`) are replaced by placeholders in `resources/placeholders/`. The game loads the real splash screen from the install folder. The 3ds Max 4 SDK and Miles' Asimp3 are not needed: the 3ds Max plugins are not built.

## Tests

Unit tests with [GoogleTest](https://github.com/google/googletest) live in `Common/Tests`. Those that need the engine are built once per game, by `Generals/Code/Tests` and `GeneralsMD/Code/Tests`. They cover the parts that are portable already: `BaseType.h` and the compatibility headers, the compression codecs, helpers of the console tools, the loaders of maps and models, and the Apt library of The Battle for Middle-earth. The `linux-x64`, `windows-x64` and `windows-x86` presets build them (CMake option `RTS_BUILD_TESTS`, vcpkg manifest feature `tests`); VC6 does not, as GoogleTest needs C++17.

```sh
ctest --preset linux-x64      # or windows-x86
```

The data of the games is not in the repository. With the folders of the games in `RTS_TEST_GENERALS` and `RTS_TEST_ZEROHOUR`, the tests also load all of their maps and models (`asset_test.cpp`):

```sh
RTS_TEST_GENERALS=<folder of Generals> RTS_TEST_ZEROHOUR=<folder of Zero Hour> ctest --preset linux-x64
```

In the same way, `apt_test.cpp` plays all Apt movies of The Battle for Middle-earth (`RTS_TEST_BFME`), The Battle for Middle-earth II (`RTS_TEST_BFME2`) and The Rise of the Witch-king (`RTS_TEST_ROTWK`).

GitHub Actions (`linux.yml`, `msvc.yml` and `vc6.yml` in `.github/workflows`) builds with GCC on Linux, Visual Studio 2026 on Windows and Visual C++ 6.0, and runs the tests of the first two, with the maps, models and Apt movies of the games (not those of The Rise of the Witch-king) if it has access to them. The preset `linux-x64-coverage` (CMake option `RTS_COVERAGE`, for GCC and Clang) counts which lines the tests run, and [Codecov](https://codecov.io/gh/LibreSAGE/LibreSAGE) shows the result.

## Known Issues

Windows has a policy where executables that contain words “version”, “update” or “install” in their filename will require UAC Elevation to run. This will affect “versionUpdate” and “buildVersionUpdate” projects from running as post-build events. Renaming the output binary name for these projects to not include these words should resolve the issue for you.
