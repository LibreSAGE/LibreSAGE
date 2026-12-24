# Visual Studio (x86) under Wine, from Linux (msvc-wine, cmake/toolchains/msvc-wine.cmake).
# Static libraries against the C runtime DLL, like the game.
set(VCPKG_TARGET_ARCHITECTURE x86)
set(VCPKG_CRT_LINKAGE dynamic)
set(VCPKG_LIBRARY_LINKAGE static)
set(VCPKG_CHAINLOAD_TOOLCHAIN_FILE "${CMAKE_CURRENT_LIST_DIR}/../toolchains/msvc-wine.cmake")

# GameSpy as EA built it: Windows Sockets 1 (wsock32), which the game links.
if(PORT STREQUAL "gamespy-sdk")
    list(APPEND VCPKG_CMAKE_CONFIGURE_OPTIONS -DGS_WINSOCK2=OFF)
endif()
