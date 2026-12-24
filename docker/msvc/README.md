# Visual Studio 2026 Docker build

This builds the root `CMakeLists.txt` with the current Microsoft compiler (MSVC 14.52 from Visual Studio 2026, 32-bit x86 target) under Wine. The toolset comes from Microsoft's servers through [msvc-wine](https://github.com/mstorsjo/msvc-wine), pinned by commit. Its license does not allow redistribution, so the image is only built locally.

```sh
docker/msvc/build.sh                  # preset msvc (Release) -> build/msvc/GeneralsMD/Code/Run/RTS.exe
docker/msvc/build.sh msvc-debug       # or msvc-internal
docker/msvc/build.sh msvc -- -k 0     # arguments after -- go to cmake --build
```

The first `docker build` downloads about 4 GB and the image takes about 11 GB. `CMAKE_ARGS` passes extra configure arguments, for example `CMAKE_ARGS=-DRTS_BUILD_GENERALS=OFF`.

Unlike the VC6 image, CMake and Ninja are the native Linux programs. They call msvc-wine's wrapper scripts (`cl`, `link`, `rc`, ...), which run the Windows tools under Wine. A few things are needed for that:
- The tools are the 32-bit ones (`Hostx86`). `#import` reads `BrowserEngine.dll`'s type library through Wine's `oleaut32`, which reports the vtable offsets for the pointer size of the reading process: the 64-bit `cl.exe` generated interfaces with a gap before every method.
- `cmake/toolchains/msvc-wine.cmake` names the wrapper scripts. Its `CMAKE_CROSSCOMPILING_EMULATOR=wine` runs the Windows programs the build itself uses (`shdpp.exe`, `nvasm`).
- `lib.sh` (the toolchain's `CMAKE_AR`) archives through a response file. On a Linux host Ninja does not use one, and the command line of the engine libraries is longer than the 32K that Windows allows.
- `mspdbsrv.exe`, which `cl /Zi` talks to, is started once before the build (and needs `winbind`). Started by `cl` itself, it inherits the output pipe of the wrapper script, which then never finishes.
- `entrypoint.sh` copies Microsoft's runtime DLLs (`vcruntime140.dll`, `msvcp140.dll`, `ucrtbase.dll`) to `build/<preset>/runtime/` for running the game.

## vcpkg

As with VC6, the presets use vcpkg's toolchain file and chain-load `cmake/toolchains/msvc-wine.cmake`; vcpkg builds the packages of `vcpkg.json` for the triplet `x86-windows-msvcwine` (`cmake/vcpkg-triplets/`) with the same wrapper scripts, without the feature `vc6`. The image has vcpkg at the commit of `vcpkg-configuration.json`'s baseline, and the caches are in `build/vcpkg-cache/` (see [the VC6 README](../vc6/README.md#vcpkg)).

## Compiler settings

The language is C++20 with MSVC's own standard library, instead of STLport:
- `/Zc:char8_t-` keeps `u8"..."` literals arrays of `char`.
- `/permissive` keeps the non-conforming code the game still has accepted. The C++20 switch would otherwise imply `/permissive-`.

STLport's `std::hash_map` becomes a thin class over `std::unordered_map` (`STLTypedefs.h`). Unlike the standard one, STLport's `hash<const char*>` hashes the characters, so `rts::hash<const char*>` does that too.

## Replay check

`docker/vc6/replay-check.sh` also plays replays with these builds. `RUNTIME` gives it the runtime DLLs, which are then used instead of Wine's own:

```sh
EXE=build/msvc/GeneralsMD/Code/Run/RTS.exe RUNTIME=build/msvc/runtime \
  docker/vc6/replay-check.sh GeneralsMD <retail install> <replay dir>
```

With the GeneralsReplays sets, every replay of both games goes out of sync at its first CRC (frame 110). The game logic is not expected to stay in sync with the retail VC6 build yet: the floating-point code differs (SSE2 instead of x87, different math functions), and so does the iteration order of the hash maps.
