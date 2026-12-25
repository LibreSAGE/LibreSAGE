# Command & Conquer Generals: the game (RTS.exe) and the libraries it links, as in
# RTS.dsw. Target names start with g_.

# Where the game is assembled: the executable and the shaders it loads from its directory.
set(RTS_RUN_DIR "${CMAKE_CURRENT_BINARY_DIR}/Run")
file(MAKE_DIRECTORY "${RTS_RUN_DIR}/Shaders")

# Libraries/Include: headers of this game (Granny, MSS).
# Code that differs between the games (Lib/BaseType.h) tells them apart with this define.
add_compile_definitions(RTS_GAME_GENERALS)

add_library(g_libraries INTERFACE)
target_include_directories(g_libraries INTERFACE Libraries/Include)

# Not ported yet: Windows only.
if(WIN32)
    add_subdirectory(Libraries/Source/WWVegas/WWDebug)
    add_subdirectory(Libraries/Source/WWVegas/WWLib)
    add_subdirectory(Libraries/Source/WWVegas/WWMath)
    add_subdirectory(Libraries/Source/WWVegas/WWSaveLoad)
    add_subdirectory(Libraries/Source/WWVegas/Wwutil)
    add_subdirectory(Libraries/Source/WWVegas/WW3D2)
    add_subdirectory(GameEngine)
    add_subdirectory(GameEngineDevice)
    add_subdirectory(Main)
endif()

if(RTS_BUILD_TOOLS)
    add_subdirectory(Tools)
endif()

if(RTS_BUILD_TESTS)
    add_subdirectory(Tests)
endif()
