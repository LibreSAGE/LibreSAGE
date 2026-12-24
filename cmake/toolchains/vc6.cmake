# Visual C++ 6.0 SP6 under Wine, driven by CMake and Ninja on Linux (the cnc-vc6 image,
# docker/vc6/cmake-entrypoint.sh). The compiler, linker, librarian and resource compiler
# are the scripts in docker/vc6/bin, which run VC6's tools under Wine and translate the
# paths. VC6_DIR (environment) is the VC6 installation, by default /build/tools/vs6.
set(CMAKE_SYSTEM_NAME Windows)
set(CMAKE_SYSTEM_PROCESSOR x86)

get_filename_component(_vc6_bin "${CMAKE_CURRENT_LIST_DIR}/../../docker/vc6/bin" ABSOLUTE)
set(CMAKE_C_COMPILER "${_vc6_bin}/cl")
set(CMAKE_CXX_COMPILER "${_vc6_bin}/cl")
set(CMAKE_LINKER "${_vc6_bin}/link" CACHE FILEPATH "")
set(CMAKE_AR "${_vc6_bin}/lib" CACHE FILEPATH "")
set(CMAKE_RC_COMPILER "${_vc6_bin}/rc")
unset(_vc6_bin)

# The libraries of VC6, for the few places that need one of them by path.
if(DEFINED ENV{VC6_DIR})
    set(VC6_DIR "$ENV{VC6_DIR}")
else()
    set(VC6_DIR "/build/tools/vs6")
endif()

# Windows programs the build runs (nvasm, shdpp).
set(CMAKE_CROSSCOMPILING_EMULATOR wine)
