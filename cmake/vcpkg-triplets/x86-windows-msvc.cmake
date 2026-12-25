# Visual Studio (x86) on Windows, from a Developer Command Prompt for x86. Static libraries
# against the C runtime DLL, like the game.
set(VCPKG_TARGET_ARCHITECTURE x86)
set(VCPKG_CRT_LINKAGE dynamic)
set(VCPKG_LIBRARY_LINKAGE static)

# GameSpy as EA built it: Windows Sockets 1 (wsock32), which the game links.
if(PORT STREQUAL "gamespy-sdk")
    list(APPEND VCPKG_CMAKE_CONFIGURE_OPTIONS -DGS_WINSOCK2=OFF)
endif()
