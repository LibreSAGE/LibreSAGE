# SAGE Engine Source Code

[![Linux](https://github.com/LibreSAGE/LibreSAGE/actions/workflows/linux.yml/badge.svg?branch=modernize)](https://github.com/LibreSAGE/LibreSAGE/actions/workflows/linux.yml?query=branch%3Amodernize)
[![MSVC](https://github.com/LibreSAGE/LibreSAGE/actions/workflows/msvc.yml/badge.svg?branch=modernize)](https://github.com/LibreSAGE/LibreSAGE/actions/workflows/msvc.yml?query=branch%3Amodernize)
[![VC6](https://github.com/LibreSAGE/LibreSAGE/actions/workflows/vc6.yml/badge.svg?branch=modernize)](https://github.com/LibreSAGE/LibreSAGE/actions/workflows/vc6.yml?query=branch%3Amodernize)
[![codecov](https://codecov.io/gh/LibreSAGE/LibreSAGE/branch/modernize/graph/badge.svg?token=yOd513QpUq)](https://codecov.io/gh/LibreSAGE/LibreSAGE/tree/modernize)

This repository includes source code for Command & Conquer Generals, and its expansion pack Zero Hour.

[doc/CHANGES.md](doc/CHANGES.md) lists what these games do differently here.

## Dependencies

[![ffmpeg](https://img.shields.io/badge/ffmpeg-9.0.2-blue)](https://vcpkg.io/en/package/ffmpeg)
[![fontconfig](https://img.shields.io/badge/fontconfig-2.17.1-blue)](https://vcpkg.io/en/package/fontconfig)
[![freetype](https://img.shields.io/badge/freetype-2.14.3-blue)](https://vcpkg.io/en/package/freetype)
[![gtest](https://img.shields.io/badge/gtest-1.18.0-blue)](https://vcpkg.io/en/package/gtest)
[![icu](https://img.shields.io/badge/icu-78.3-blue)](https://vcpkg.io/en/package/icu)
[![sdl3](https://img.shields.io/badge/sdl3-3.4.18-blue)](https://vcpkg.io/en/package/sdl3)
[![bink-sdk-stub](https://img.shields.io/badge/bink--sdk--stub-2026--12--21-blue)](https://github.com/feliwir/vcpkg-registry/tree/main/ports/bink-sdk-stub)
[![dxvk-native](https://img.shields.io/badge/dxvk--native-3.2.1-blue)](https://github.com/feliwir/vcpkg-registry/tree/main/ports/dxvk-native)
[![gamespy-sdk](https://img.shields.io/badge/gamespy--sdk-2026--03--18-blue)](https://github.com/feliwir/vcpkg-registry/tree/main/ports/gamespy-sdk)
[![lzhl](https://img.shields.io/badge/lzhl-1.0-blue)](https://github.com/feliwir/vcpkg-registry/tree/main/ports/lzhl)
[![miles-sdk-stub](https://img.shields.io/badge/miles--sdk--stub-2026--01--16-blue)](https://github.com/feliwir/vcpkg-registry/tree/main/ports/miles-sdk-stub)
[![min-dx8-sdk](https://img.shields.io/badge/min--dx8--sdk-2026--01--05-blue)](https://github.com/feliwir/vcpkg-registry/tree/main/ports/min-dx8-sdk)
[![miniaudio](https://img.shields.io/badge/miniaudio-2026--11--25-blue)](https://github.com/feliwir/vcpkg-registry/tree/main/ports/miniaudio)
[![nbench](https://img.shields.io/badge/nbench-2014--08--15-blue)](https://github.com/feliwir/vcpkg-registry/tree/main/ports/nbench)
[![nvasm-stub](https://img.shields.io/badge/nvasm--stub-2026--12--24-blue)](https://github.com/feliwir/vcpkg-registry/tree/main/ports/nvasm-stub)
[![safedisc-stub](https://img.shields.io/badge/safedisc--stub-2026--12--24-blue)](https://github.com/feliwir/vcpkg-registry/tree/main/ports/safedisc-stub)
[![stlport](https://img.shields.io/badge/stlport-4.5.3-blue)](https://github.com/feliwir/vcpkg-registry/tree/main/ports/stlport)
[![vc6-dbghelp](https://img.shields.io/badge/vc6--dbghelp-2026--12--24-blue)](https://github.com/feliwir/vcpkg-registry/tree/main/ports/vc6-dbghelp)
[![zlib](https://img.shields.io/badge/zlib-1.3.2-blue)](https://github.com/feliwir/vcpkg-registry/tree/main/ports/zlib)

## Compiling

Set `VCPKG_ROOT` to a [vcpkg](https://vcpkg.io) checkout, then build with the preset of your platform.

Linux (GCC or Clang):

```sh
cmake --preset linux-x64
cmake --build --preset linux-x64
```

Windows (Visual Studio 2026, in a Developer Command Prompt for x86):

```bat
cmake --preset windows-x86
cmake --build --preset windows-x86
```

See [doc/BUILDING.md](doc/BUILDING.md) for the requirements, the other presets and the tests. To use the compiled binaries, you must own the game, for example from [Steam](https://store.steampowered.com/bundle/39394/Command__Conquer_The_Ultimate_Collection/) or the [EA App](https://www.ea.com/en-gb/games/command-and-conquer/command-and-conquer-the-ultimate-collection/buy/pc).

## License

This repository and its contents are licensed under the GPL v3 license, with additional terms applied. Please see [LICENSE.md](LICENSE.md) for details.
