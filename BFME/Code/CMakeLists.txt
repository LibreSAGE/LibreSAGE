# The Battle for Middle-earth: the engine as far as it is shared with Generals and Zero Hour, and a
# program that gets through a part of the start. Target names start with b_.

# Where the game is assembled.
set(RTS_RUN_DIR "${CMAKE_CURRENT_BINARY_DIR}/Run")
file(MAKE_DIRECTORY "${RTS_RUN_DIR}")

# Code that differs between the games (such as Common/GameEngine) tells them apart with this define.
add_compile_definitions(RTS_GAME_BFME)

# The game needs Direct3D 8: from the DirectX 8 SDK on Windows, or from DXVK.
if(WIN32 OR RTS_DXVK)
    # Zero Hour's shaders, which its W3DVolumetricShadow.cpp needs.
    if(NOT TARGET z_wwshade)
        add_subdirectory("${PROJECT_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/WWVegas/wwshade" wwshade)
    endif()
    add_subdirectory(GameEngine)
    add_subdirectory(GameEngineDevice)
endif()

# Only the program with SDL3 so far.
if(RTS_SDL3 AND (WIN32 OR RTS_DXVK))
    add_subdirectory(Main)
endif()

if(RTS_BUILD_TESTS)
    add_subdirectory(Tests)
endif()
