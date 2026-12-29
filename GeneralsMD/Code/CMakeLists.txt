# Command & Conquer Generals Zero Hour: the game (RTS.exe) and the libraries it links,
# as in RTS.dsw. Target names start with z_.

# Where the game is assembled: the executable and the shaders it loads from its directory.
set(RTS_RUN_DIR "${CMAKE_CURRENT_BINARY_DIR}/Run")
file(MAKE_DIRECTORY "${RTS_RUN_DIR}/Shaders")

# Libraries/Include: headers of this game (rts/debug.h, rts/profile.h).
# Code that differs between the games (such as Common/GameEngine) tells them apart with this define.
add_compile_definitions(RTS_GAME_ZEROHOUR)

add_library(z_libraries INTERFACE)
target_include_directories(z_libraries INTERFACE Libraries/Include)

# The shaders of WW3D2 need Direct3D 8: the SDK on Windows, DXVK elsewhere.
if(WIN32 OR RTS_DXVK)
    add_subdirectory(Libraries/Source/WWVegas/wwshade)
endif()

# The game needs Direct3D 8, too.
if(WIN32 OR RTS_DXVK)
    add_subdirectory(GameEngine)
    add_subdirectory(GameEngineDevice)
endif()

# Windows only: the libraries of the original project for debugging.
if(WIN32)
    add_subdirectory(Libraries/Source/debug)
    add_subdirectory(Libraries/Source/profile)
endif()

# Elsewhere the game is the one with SDL3.
if(WIN32 OR (RTS_DXVK AND RTS_SDL3))
    add_subdirectory(Main)
endif()

# The tools that differ between the games (Common/Tools).
if(RTS_BUILD_TOOLS)
    set(RTS_GAME_PREFIX z)
    set(RTS_GAME_DIR "${CMAKE_CURRENT_SOURCE_DIR}")
    set(RTS_GAME_LIBRARIES c_eabrowserdispatch z_wwshade z_profile)
    rts_add_game_tools()
endif()

if(RTS_BUILD_TESTS)
    add_subdirectory(Tests)
endif()
