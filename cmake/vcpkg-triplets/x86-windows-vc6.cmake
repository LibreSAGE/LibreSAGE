# Visual C++ 6.0 under Wine, from Linux (cmake/toolchains/vc6.cmake). Static libraries
# against the C runtime DLL, like the game.
set(VCPKG_TARGET_ARCHITECTURE x86)
set(VCPKG_CRT_LINKAGE dynamic)
set(VCPKG_LIBRARY_LINKAGE static)
set(VCPKG_CHAINLOAD_TOOLCHAIN_FILE "${CMAKE_CURRENT_LIST_DIR}/../toolchains/vc6.cmake")
# VC6 cannot write one PDB from parallel compiles: debug information goes into the objects.
set(VCPKG_CMAKE_CONFIGURE_OPTIONS
    -DCMAKE_POLICY_DEFAULT_CMP0141=NEW
    -DCMAKE_MSVC_DEBUG_INFORMATION_FORMAT=Embedded
)
# VC6's C runtime is msvcrt.dll.
set(VCPKG_POLICY_ALLOW_OBSOLETE_MSVCRT enabled)

# GameSpy as EA built it: Windows Sockets 1 (wsock32), which the game links.
if(PORT STREQUAL "gamespy-sdk")
    list(APPEND VCPKG_CMAKE_CONFIGURE_OPTIONS -DGS_WINSOCK2=OFF)
endif()
