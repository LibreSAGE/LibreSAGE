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
- The MFC 4.2 runtime that `msdev.exe` needs, taken from Microsoft's VC6 redistributable and checked against a SHA-256 hash.

The repository is bind-mounted at `/build/cnc`, and these scripts run from the mount, so you can edit them without rebuilding the image.

## Dependencies

`entrypoint.sh` runs `deps/fetch-deps.sh` and then points `INCLUDE`/`LIB` at the replacement SDKs, as EA's VC6 IDE did through its global directory settings. It also builds the stub libraries and tools that the projects link against or run (`mss32`, `binkw32`, `Dbghelp.lib` and `nvasm.exe`) into `build/vc6/stubs/`. [`deps/README.md`](../../deps/README.md) lists what replaces each missing SDK.

## Wine quirks

- msdev rejects `.dsp`/`.dsw` files without CRLF line endings. The root `.gitattributes` enforces CRLF for them.
- `msdev.exe` creates a hidden window even in `/MAKE` mode, so the build runs under `xvfb-run`. Any wineserver started earlier without a display must exit first.
- msdev's `/OUT` log and its exit code are unreliable under Wine. The script reads `msdev.com`'s stdout and checks for `- 0 error(s)`.
