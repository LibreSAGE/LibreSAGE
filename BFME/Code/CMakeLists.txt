# The Battle for Middle-earth: so far the engine as far as it is shared with Generals and Zero
# Hour (Common), without a program. Target names start with b_.

# Code that differs between the games (such as Common/GameEngine) tells them apart with this define.
add_compile_definitions(RTS_GAME_BFME)

# The game needs Direct3D 8: from the DirectX 8 SDK on Windows, or from DXVK.
if(WIN32 OR RTS_DXVK)
    add_subdirectory(GameEngine)
    add_subdirectory(GameEngineDevice)
endif()
