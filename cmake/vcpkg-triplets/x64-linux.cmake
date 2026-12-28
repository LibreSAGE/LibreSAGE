# 64-bit Linux: static libraries, like the triplet of the same name in vcpkg.
set(VCPKG_TARGET_ARCHITECTURE x64)
set(VCPKG_CRT_LINKAGE dynamic)
set(VCPKG_LIBRARY_LINKAGE static)
set(VCPKG_CMAKE_SYSTEM_NAME Linux)

# DXVK loads libSDL3.so.0 at runtime and gets the game's window from it. It has to be the
# library that the game itself uses, so SDL can't be linked statically.
if(PORT STREQUAL "sdl3")
    set(VCPKG_LIBRARY_LINKAGE dynamic)
endif()
