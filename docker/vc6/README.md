# VC6 Docker build

This builds EA's original Visual C++ 6.0 workspaces (`Generals/Code/RTS.dsw` and `GeneralsMD/Code/RTS.dsw`) exactly as EA did: with `msdev.com /MAKE`. It runs under Wine on Linux and needs no Windows machine and no VC6 installation.

```sh
docker/vc6/build.sh GeneralsMD Release    # -> GeneralsMD/Run/RTS.exe
docker/vc6/build.sh Generals Release      # -> Generals/Run/RTS.exe
```

The arguments are the game (`GeneralsMD` or `Generals`) and the configuration (`Release`, `Debug`, `Internal` or `Profile`). Optional environment variables:
- `TARGET`: another project from the workspace (the default is `RTS`).
- `MSDEV_ARGS`: extra msdev arguments, for example `MSDEV_ARGS=/REBUILD`.

`build.sh Generals Release -- bash` opens a shell inside the prepared environment.

The build log is written to `build/vc6/<Game>-<Target>-<Config>.log`.

## Image

- Debian 12 with winehq-stable, Xvfb and cabextract.
- VC6 SP6 (cl 12.00.8804) from [itsmattkc/MSVC600](https://github.com/itsmattkc/MSVC600), pinned by commit.
- The MFC 4.2 runtime that `msdev.exe` needs, taken from Microsoft's VC6 redistributable and checked against a SHA-256 hash. The redistributable's `msvcrt.dll` is kept aside for the replay check.
- 32-bit Mesa (llvmpipe), so that the game itself can run under Wine for the replay check.

The repository is bind-mounted at `/build/cnc`, and these scripts run from the mount, so you can edit them without rebuilding the image.

## Dependencies

`entrypoint.sh` runs `deps/fetch-deps.sh` and then points `INCLUDE`/`LIB` at the replacement SDKs, as EA's VC6 IDE did through its global directory settings. It also builds the stub libraries and tools that the projects link against or run (`mss32`, `binkw32`, `Dbghelp.lib` and `nvasm.exe`) into `build/vc6/stubs/`. [`deps/README.md`](../../deps/README.md) lists what replaces each missing SDK.

## Wine quirks

- msdev rejects `.dsp`/`.dsw` files without CRLF line endings. The root `.gitattributes` enforces CRLF for them.
- `msdev.exe` creates a hidden window even in `/MAKE` mode, so the build runs under `xvfb-run`. Any wineserver started earlier without a display must exit first.
- msdev's `/OUT` log and its exit code are unreliable under Wine. The script reads `msdev.com`'s stdout and checks for `- 0 error(s)`.

## Replay check

`replay-check.sh` plays replays back with the built Release `RTS.exe` against a retail installation and checks that the game state stays in sync with the recording, CRC by CRC:

```sh
docker/vc6/replay-check.sh GeneralsMD "<Zero Hour install>" <replays>/GeneralsZH/1.04/Replays
docker/vc6/replay-check.sh Generals   "<Generals install>"  <replays>/Generals/1.08/Replays [replay.rep ...]
```

The retail installation and the replay folder are mounted read-only. Custom maps are taken from `<replay folder>/../Maps` if that folder exists. Each replay gets a verdict: `PASS`, `MISMATCH`, `ERROR`, `TIMEOUT` (`TIMEOUT` seconds per replay, 1800 by default) or `CRASH`. A failing replay does not stop the run. Logs and `summary.txt` are written to `build/replays/<Game>/`.

The game is started with `-replayCheck <replay>`. This plays the replay with no frame limit and without drawing after the first frame. The game prints one `REPLAYCHECK:` line and exits with 0 (the replay or the match ended), 1 (CRC mismatch) or 2 (the replay cannot be played).

The [GeneralsReplays](https://github.com/TheSuperHackers/GeneralsReplays) sets (Generals 1.08, Zero Hour 1.04) pass with the Steam versions of both games. A build with 1% more weapon damage is reported as a mismatch within the first fight.

Under Wine, two settings are needed for results that match retail Windows:
- Microsoft's `msvcrt.dll` instead of Wine's. Wine's `acos`/`asin`/`pow`/`fmod` differ in the last bit, and replays go out of sync after a few minutes.
- No Direct3D command-stream thread (`csmt=0`). With it, some replays went out of sync at random frames.

Even so, a replay occasionally goes out of sync at a random frame (about 1 run in 30) and passes when run again. The cause is not known yet.
