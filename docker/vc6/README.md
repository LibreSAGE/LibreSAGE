# VC6 Docker build

This builds the root `CMakeLists.txt` with Visual C++ 6.0 SP6, the compiler EA shipped the games with. CMake and Ninja are the Linux programs; only VC6's tools run under Wine, so it needs no Windows machine and no VC6 installation.

```sh
docker/vc6/build.sh                  # preset vc6 (Release) -> build/vc6/GeneralsMD/Code/Run/RTS.exe
docker/vc6/build.sh vc6-debug        # or vc6-internal
docker/vc6/build.sh vc6 -- -k 0      # arguments after -- go to cmake --build
```

`CMAKE_ARGS` passes extra configure arguments, for example `CMAKE_ARGS=-DRTS_BUILD_GENERALS=OFF`. The dependencies come from vcpkg (see [vcpkg](#vcpkg)).

The presets use the toolchain file `cmake/toolchains/vc6.cmake`. It names the scripts in `bin/` as compiler (`cl`), linker (`link`), librarian (`lib`) and resource compiler (`rc`); `midl` and `dumpbin` are found next to them. Each script runs the VC6 tool under Wine through `bin/wine-vc6.sh`, which:
- turns absolute Linux paths in the arguments into `Z:\...` paths. VC6 would read `/build/...` as an option, and the paths end up in the programs (`__FILE__`, the PDB name) spelled as Windows CMake wrote them.
- passes the arguments of `link` and `lib` in a response file, because Ninja on Linux puts them on the command line and a large link exceeds the 32K limit of Windows.
- sets `INCLUDE`/`LIB` to VC6's own folders only. Every other path comes from the CMake targets.
- removes the CRs from the output and turns the file names of diagnostics back into Linux paths.

`VC6_DIR` names another VC6 installation (default `/build/tools/vs6`). Windows programs that the build runs (`nvasm`, `shdpp`) go through `CMAKE_CROSSCOMPILING_EMULATOR=wine`.

VC6 cannot report the headers a source includes (newer compilers have `/showIncludes`), so Ninja would not rebuild anything after a header change. CMake therefore builds `cmake/vc6deps.c` with VC6 when it configures and runs every compile through it. After a successful compile, it follows the `#include` lines and writes the headers it finds to the `.d` file Ninja reads. A Windows program cannot start the `cl` script, so CMake hands `vc6deps.exe` to the script in `VC6DEPS`, and the script runs the compile through it; the script also sets `VC6DEPS_UNIX`, so the `.d` file names the headers by their Linux paths, each part in the case it has on disk. Like CMake's own scanner for makefiles, it ignores `#if`, so a header may cause a rebuild it did not need to.

The Release objects of both games matched those of EA's original VC6 projects (`.dsp`/`.dsw`, built with `msdev.com /MAKE` before they were removed), compared section by section without debug information and timestamps, with two kinds of exceptions:
- **Libraries with a precompiled header** (GameEngine, debug, profile). They use CMake's `target_precompile_headers()`, which creates the PCH from a generated source and forces it into every file with `/FI`. msdev created it from the project's own source (`PreRTS.cpp`, `_pch.cpp`). This changes VC6's output for some files.
- **Objects that VC6 does not build reproducibly** across build environments:
  - `GhostObject.cpp` initializes a `Bool` from `0.0f`, and VC6 stores a byte of uninitialized compiler memory there.
  - In `HeightMap.cpp`, `w3dexclusionlist.cpp`, and in Generals also `W3DAssetManager.cpp` and `W3DModelDraw.cpp`, the optimizer lays out an epilogue, exception-handling sections or stack slots differently.

To get this parity, the CMake build replicates several behaviours of msdev, the VC6 IDE:
- `/YX` automatic precompiled headers change VC6's code generation. `rts_target_vc6_auto_pch()` gives each source its own automatic PCH.
- Browse information (`/Fr`, used by the Generals projects) changes it too, through VC6's internal symbol numbering. `rts_target_vc6_browse_info()` turns it on where the project had it.
- msdev merged dependent static libraries into the engine libraries. CMake does this with `OBJECT` libraries. In Generals, Compression is not a dependency of the engine libraries, so it remains a library of its own.
- msdev passed every library to the linker twice, first by name and then by path. The game relies on this: WWLib's `_purecall` must win over the CRT's. `GeneralsMD/Code/Main/CMakeLists.txt` keeps that order.
- VC6's linker runs out of memory with debug information from every library. VC6 Release builds therefore keep `/Z7` debug information only in executables. This does not change the code.

## vcpkg

The presets use vcpkg's toolchain file and chain-load `cmake/toolchains/vc6.cmake`. When CMake configures, vcpkg installs the packages of `vcpkg.json` for the triplet `x86-windows-vc6` (`cmake/vcpkg-triplets/`), with the feature `vc6` (STLport, `vc6-dbghelp`). It builds them with the same VC6 scripts: static libraries against the C runtime DLL, debug information in the objects (VC6 cannot write one PDB from parallel compiles). The ports of the game's own dependencies come from [feliwir/vcpkg-registry](https://github.com/feliwir/vcpkg-registry), the others from vcpkg itself; `vcpkg-configuration.json` pins both by commit. zlib is vcpkg's port with a small patch for VC6 (no `long long`, no `EWOULDBLOCK`).

vcpkg itself is cloned at the same commit into the image (`VCPKG_ROOT=/build/tools/vcpkg`). Its binary cache, downloads and registry clones are kept in `build/vcpkg-cache/`, so a new container restores the packages instead of building them again. To try changed ports before they are pushed, mount the registry and set `VCPKG_OVERLAY_PORTS`:

```sh
DOCKER_RUN_ARGS="-v $HOME/vcpkg-registry:/build/registry:ro -e VCPKG_OVERLAY_PORTS=/build/registry/ports" \
  docker/vc6/build.sh
```

## Image

- Debian 12 with winehq-stable, Xvfb and cabextract.
- CMake and Ninja for Linux, checked against SHA-256 hashes.
- vcpkg, pinned by commit, and the Linux C compiler and `pkg-config` it needs for its host tools.
- VC6 SP6 (cl 12.00.8804) from [itsmattkc/MSVC600](https://github.com/itsmattkc/MSVC600), pinned by commit.
- `msvcrt.dll` from Microsoft's VC6 redistributable, checked against a SHA-256 hash, for the replay check.
- 32-bit Mesa (llvmpipe), so that the game itself can run under Wine for the replay check.

The repository is bind-mounted at `/build/cnc`, and these scripts run from the mount, so you can edit them without rebuilding the image.

## Replay check

`replay-check.sh` plays replays back with the Release `RTS.exe` of the preset `vc6` (`EXE` selects another one, relative to the repository root) against a retail installation and checks that the game state stays in sync with the recording, CRC by CRC:

```sh
docker/vc6/replay-check.sh GeneralsMD "<Zero Hour install>" <replays>/GeneralsZH/1.04/Replays
docker/vc6/replay-check.sh Generals   "<Generals install>"  <replays>/Generals/1.08/Replays [replay.rep ...]
```

The retail installation and the replay folder are mounted read-only. Custom maps are taken from `<replay folder>/../Maps` if that folder exists. Each replay gets a verdict: `PASS`, `MISMATCH`, `ERROR`, `TIMEOUT` (`TIMEOUT` seconds per replay, 1800 by default) or `CRASH`. A failing replay does not stop the run. Logs and `summary.txt` are written to `build/replays/<Game>/`.

Zero Hour also loads the `.big` files of Generals, by default from `ZH_Generals` in the Zero Hour installation (the Steam layout); `GENERALSDATA` names a separate Generals 1.08 installation instead. `RETRIES` plays a failing replay again up to that many times (0 by default); the summary keeps every verdict.

Wine's debugger is disabled, so a crash is reported at once. The game is started with `-replayCheck <replay>`. This plays the replay with no frame limit and without drawing after the first frame. The game prints one `REPLAYCHECK:` line and exits with 0 (the replay or the match ended), 1 (CRC mismatch) or 2 (the replay cannot be played).

For builds that do not stay in sync with the retail games there is `-replayContinue <replay>`: it also prints the CRCs of the game (`REPLAYCRC: <frame> <CRC>`) and plays on after a mismatch, which still gives exit code 1 at the end. `scripts/replay-crc.sh` uses it to compare the CRCs of two Linux builds, a quick check that a change did not alter the simulation.

The [GeneralsReplays](https://github.com/TheSuperHackers/GeneralsReplays) sets (Generals 1.08, Zero Hour 1.04) pass with the Steam versions of both games. A build with 1% more weapon damage is reported as a mismatch within the first fight.

Under Wine, three settings are needed for results that match retail Windows:
- Microsoft's `msvcrt.dll` instead of Wine's. Wine's `acos`/`asin`/`pow`/`fmod` differ in the last bit, and replays go out of sync after a few minutes.
- No Direct3D command-stream thread (`csmt=0`). With it, some replays went out of sync at random frames.
- A sound device, here ALSA's null device. Without one the game turns audio off, and scripted sounds then skip the logic random numbers they draw otherwise: some replays go out of sync at the same frame every time.

Even so, a replay occasionally goes out of sync at a random frame (about 1 run in 30) and passes when run again. The cause is not known yet.

The CI (job `replays` in `.github/workflows/vc6.yml`) runs the check for both games with the artifact of the `vc6` build and `RETRIES=1`. It takes the game data from the private S3 bucket of the main branch (secrets `AWS_ACCESS_KEY_ID`/`AWS_SECRET_ACCESS_KEY`, variables `SAGE_DATA_S3_BUCKET`, `SAGE_DATA_AWS_REGION`, `SAGE_DATA_VERSION`) and skips the replays without these secrets, e.g. in pull requests from forks.
