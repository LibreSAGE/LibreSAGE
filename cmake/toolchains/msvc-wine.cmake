# Visual Studio (x86) under Wine, driven by CMake and Ninja on Linux (the cnc-msvc image,
# docker/msvc/entrypoint.sh). msvc-wine's scripts (cl, link, lib, rc, ...) run the tools
# under Wine; they are on the PATH. lib goes through docker/msvc/lib.sh, which passes the
# arguments in a response file.
set(CMAKE_SYSTEM_NAME Windows)
set(CMAKE_SYSTEM_PROCESSOR x86)

set(CMAKE_C_COMPILER cl)
set(CMAKE_CXX_COMPILER cl)
set(CMAKE_RC_COMPILER rc)
get_filename_component(_msvc_wine_lib "${CMAKE_CURRENT_LIST_DIR}/../../docker/msvc/lib.sh" ABSOLUTE)
set(CMAKE_AR "${_msvc_wine_lib}" CACHE FILEPATH "")
unset(_msvc_wine_lib)

# Windows programs the build runs (nvasm, shdpp).
set(CMAKE_CROSSCOMPILING_EMULATOR wine)
