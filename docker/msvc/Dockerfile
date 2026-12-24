# Visual Studio 2026 (MSVC, 32-bit x86 target) build environment running under Wine.
# The Build Tools are downloaded from Microsoft by msvc-wine; their license does not allow
# redistribution, so this image is built locally only.
FROM debian:12.10-slim

ARG UID=1000
ARG GID=1000
# msvc-wine (https://github.com/mstorsjo/msvc-wine), pinned by commit.
ARG MSVC_WINE_COMMIT=38ecd7f1e1d8a0d247e68e1c35499ae089b4fe02
# Visual Studio 2026 toolset and Windows SDK.
ARG MSVC_VERSION=14.52
ARG SDK_VERSION=10.0.26100

RUN dpkg --add-architecture i386 \
    && apt-get update \
    && apt-get install -y --no-install-recommends ca-certificates wget curl gpg git python3 msitools zip unzip \
       cmake ninja-build \
    && mkdir -pm755 /etc/apt/keyrings \
    && wget -qO - https://dl.winehq.org/wine-builds/winehq.key | gpg --dearmor -o /etc/apt/keyrings/winehq-archive.key - \
    && wget -qNP /etc/apt/sources.list.d/ https://dl.winehq.org/wine-builds/debian/dists/bookworm/winehq-bookworm.sources \
    && apt-get update \
    && apt-get install -y --no-install-recommends winehq-stable \
    && apt-get clean && rm -rf /var/lib/apt/lists/*

RUN groupadd -o -g ${GID} build && useradd -o -m -u ${UID} -g ${GID} build \
    && mkdir -p /build/tools /build/tmp/home /build/cnc && chown -R ${UID}:${GID} /build

USER build
ENV WINEDEBUG=-all \
    WINEARCH=win64 \
    WINEPREFIX=/build/prefix64 \
    HOME=/build/tmp/home

RUN wineboot --init && wineserver -w

# Download the x86 toolset with ATL/MFC (MFC for the tools) and the SDK, then let msvc-wine
# add its wrapper scripts (bin/x86/cl, link, rc, mt, ...) that run the tools under Wine.
# The tools are the 32-bit ones (Hostx86): #import reads a type library through Wine's
# oleaut32, which reports vtable offsets for the pointer size of the reading process, so
# the 64-bit cl.exe would generate wrong interfaces for 32-bit COM objects (BrowserEngine).
# install.sh only knows 64-bit hosts, so it is told which one to use and where it is.
# Its fixinclude rewrites every header line by line and drops all CR and LF bytes, which
# breaks UTF-16 files such as MFC's afxres.rc; it is told to leave those alone.
WORKDIR /build/tools
RUN git init -q msvc-wine \
    && git -C msvc-wine fetch -q --depth 1 https://github.com/mstorsjo/msvc-wine.git ${MSVC_WINE_COMMIT} \
    && git -C msvc-wine checkout -q FETCH_HEAD \
    && PYTHONUNBUFFERED=1 python3 msvc-wine/vsdownload.py --accept-license --dest /build/tools/msvc \
       --msvc-version ${MSVC_VERSION} --sdk-version ${SDK_VERSION} --architecture x86 --host-arch x86 --with-asan no --with-mfc \
    && sed -i -e 's/^host=x64$/host=x86/' \
       -e 's/^if \[ -d HostX64 \]; then$/[ -d HostX86 ] \&\& mv HostX86 Hostx86\n&/' msvc-wine/install.sh \
    && sed -i -e '/open FHIN/i\      # UTF-16 files (the MFC resource scripts) would be broken by the rewrite of the line ends.\n      open(my $raw, "<:raw", "$dir/$i"); read($raw, my $bom, 2); close($raw);\n      next if($bom eq "\\xff\\xfe");' \
       msvc-wine/fixinclude \
    && msvc-wine/install.sh /build/tools/msvc \
    && rm -rf msvc-wine

# cl.exe /Zi talks to mspdbsrv.exe, which needs winbind under Wine; without it the build
# fails or hangs now and then.
USER root
RUN apt-get update \
    && apt-get install -y --no-install-recommends winbind \
    && apt-get clean && rm -rf /var/lib/apt/lists/*
USER build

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

ENV PATH=/build/tools/msvc/bin/x86:$PATH
WORKDIR /build/cnc
