# VC6 (Visual C++ 6.0 SP6) build environment running under Wine.
# Builds the original EA RTS.dsw workspaces via "msdev.com /MAKE", or the CMake project
# with the Linux CMake and Ninja.
FROM debian:12.10-slim

ARG UID=1000
ARG GID=1000
# Portable VC6 SP6 install (https://github.com/itsmattkc/MSVC600), pinned by commit.
ARG MSVC600_COMMIT=001c4bafdcf2ef4b474d693acccd35a91e848f40

# winehq-stable plus software OpenGL (Mesa llvmpipe), which Wine's Direct3D 8 needs
# when the game itself runs (replay checks).
RUN dpkg --add-architecture i386 \
    && apt-get update \
    && apt-get install -y --no-install-recommends ca-certificates wget curl gpg git cabextract zip unzip xvfb xauth \
    && mkdir -pm755 /etc/apt/keyrings \
    && wget -qO - https://dl.winehq.org/wine-builds/winehq.key | gpg --dearmor -o /etc/apt/keyrings/winehq-archive.key - \
    && wget -qNP /etc/apt/sources.list.d/ https://dl.winehq.org/wine-builds/debian/dists/bookworm/winehq-bookworm.sources \
    && apt-get update \
    && apt-get install -y --no-install-recommends winehq-stable \
       libgl1:i386 libglx-mesa0:i386 libgl1-mesa-dri:i386 \
    && apt-get clean && rm -rf /var/lib/apt/lists/*

RUN groupadd -o -g ${GID} build && useradd -o -m -u ${UID} -g ${GID} build \
    && mkdir -p /build/tools /build/tmp /build/cnc && chown -R ${UID}:${GID} /build

USER build
WORKDIR /build/tools

RUN git init -q vs6 \
    && git -C vs6 fetch -q --depth 1 https://github.com/itsmattkc/MSVC600.git ${MSVC600_COMMIT} \
    && git -C vs6 checkout -q FETCH_HEAD \
    && rm -rf vs6/.git

# CMake and Ninja for Linux. They drive VC6 through the scripts in docker/vc6/bin, which
# run its tools under Wine (cmake/toolchains/vc6.cmake).
ARG CMAKE_VERSION=3.31.6
ARG CMAKE_SHA256=5a1133ff103c71eb5120e2cc3de922733e7d8a26a98ae716397e8676adb367bf
ARG NINJA_VERSION=1.12.1
ARG NINJA_SHA256=6f98805688d19672bd699fbbfa2c2cf0fc054ac3df1f0e6a47664d963d530255
RUN wget -q -O cmake.tar.gz "https://github.com/Kitware/CMake/releases/download/v${CMAKE_VERSION}/cmake-${CMAKE_VERSION}-linux-x86_64.tar.gz" \
    && echo "${CMAKE_SHA256}  cmake.tar.gz" | sha256sum -c - \
    && tar xzf cmake.tar.gz && mv "cmake-${CMAKE_VERSION}-linux-x86_64" cmake && rm cmake.tar.gz \
    && rm -rf cmake/doc cmake/man cmake/bin/cmake-gui \
    && wget -q -O ninja.zip "https://github.com/ninja-build/ninja/releases/download/v${NINJA_VERSION}/ninja-linux.zip" \
    && echo "${NINJA_SHA256}  ninja.zip" | sha256sum -c - \
    && mkdir bin && unzip -q -d bin ninja.zip ninja && rm ninja.zip
ENV PATH="/build/tools/cmake/bin:/build/tools/bin:${PATH}"

ENV WINEDEBUG=-all \
    WINEARCH=win64 \
    WINEPREFIX=/build/prefix64 \
    HOME=/build/tmp/home \
    TMP="Z:\\build\\tmp" \
    TEMP="Z:\\build\\tmp"

# Initialise the Wine prefix once at image build time.
RUN mkdir -p /build/tmp/home && wineboot --init && wineserver -w

# The VC6 IDE (msdev.exe) needs the MFC 4.2 runtime, which the portable VC6 package
# lacks. Take it from Microsoft's VC6 redistributable (same file/hash as winetricks).
# Its msvcrt.dll is kept aside for replay checks (replay-run.sh): Wine's own msvcrt math
# (acos/asin/pow/fmod) differs in the last bits and makes replays go out of sync.
ARG VC6REDIST_URL=https://download.microsoft.com/download/vc60pro/Update/2/W9XNT4/EN-US/VC6RedistSetup_deu.exe
ARG VC6REDIST_SHA256=c2eb91d9c4448d50e46a32fecbcc3b418706d002beab9b5f4981de552098cee7
RUN mkdir /build/tmp/redist && cd /build/tmp/redist \
    && wget -q -O redist.exe "${VC6REDIST_URL}" \
    && echo "${VC6REDIST_SHA256}  redist.exe" | sha256sum -c - \
    && cabextract -q redist.exe && cabextract -q -d dlls vcredist.exe \
    && cp dlls/mfc42.dll dlls/mfc42u.dll dlls/msvcirt.dll "${WINEPREFIX}/drive_c/windows/syswow64/" \
    && mkdir -p /build/tools/vc6redist && cp dlls/msvcrt.dll /build/tools/vc6redist/ \
    && cd / && rm -rf /build/tmp/redist

# vcpkg needs a Linux C/C++ compiler for its host triplet (x64-linux) and pkg-config, even
# when it only builds Windows libraries.
USER root
RUN apt-get update \
    && apt-get install -y --no-install-recommends gcc g++ libc6-dev pkg-config \
    && apt-get clean && rm -rf /var/lib/apt/lists/*
USER build

# vcpkg, pinned by commit (a release tag); vcpkg-configuration.json uses the same commit as
# the baseline of its own ports. The caches live in the repository's build folder (see
# the entrypoint).
ARG VCPKG_COMMIT=9eec002df1cd109f8f104cd966a763daf9751489
RUN git init -q vcpkg \
    && git -C vcpkg fetch -q --depth 1 https://github.com/microsoft/vcpkg.git ${VCPKG_COMMIT} \
    && git -C vcpkg checkout -q FETCH_HEAD \
    && vcpkg/bootstrap-vcpkg.sh -disableMetrics
ENV VCPKG_ROOT=/build/tools/vcpkg

ENV VS="Z:\\build\\tools\\vs6"
ENV MSVCDir="${VS}\\VC98" \
    WINEPATH="${VS}\\VC98\\Bin;${VS}\\Common\\MSDev98\\Bin;${VS}\\Common\\Tools"

# The repository is bind-mounted at /build/cnc; the build scripts are run from there
# so they can change without rebuilding the image.
WORKDIR /build/cnc
ENTRYPOINT ["/bin/bash", "/build/cnc/docker/vc6/entrypoint.sh"]
