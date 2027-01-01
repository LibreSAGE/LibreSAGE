# The tools that do not depend on a game: built once, into Common/Run of the build folder.
# From their .dsp projects, and Renegade's W3D tools (wdump, W3DView). Target names start
# with c_.
#
# The other folders here are the tools that link the engine of a game or use its registry
# keys: each game builds its own (rts_add_game_tools). WW3D/ has the 3ds Max plugins, which
# are not built.

set(RTS_RUN_DIR "${PROJECT_BINARY_DIR}/Common/Run")

# Portable: built on every platform.
add_subdirectory(CRCDiff)
add_subdirectory(Compress)
add_subdirectory(assetcull)
add_subdirectory(buildVersionUpdate)
add_subdirectory(mangler)
add_subdirectory(matchbot)
add_subdirectory(timingTest)
add_subdirectory(versionUpdate)

# Not ported yet: 32-bit Windows only.
if(RTS_WIN32_X86)
    add_subdirectory(Babylon)
    add_subdirectory(DebugWindow)
    add_subdirectory(W3DView)
    add_subdirectory(textureCompress)
    add_subdirectory(wdump)
    add_subdirectory(wolSetup)
endif()

# Adds the tools that depend on the game to the current folder, a game's Code. Uses
# RTS_GAME_PREFIX (of the target names), RTS_GAME_DIR (the folder), RTS_GAME_LIBRARIES (what
# the programs with the engine link in this game only) and RTS_RUN_DIR (next to the game).
function(rts_add_game_tools)
    # Not ported yet: 32-bit Windows only.
    if(NOT RTS_WIN32_X86)
        return()
    endif()
    foreach(tool Autorun GUIEdit ImagePacker Launcher MapCacheBuilder PATCHGET ParticleEditor WorldBuilder)
        add_subdirectory("${PROJECT_SOURCE_DIR}/Common/Tools/${tool}" "Tools/${tool}")
        rts_vc6_configure_targets("${CMAKE_CURRENT_BINARY_DIR}/Tools/${tool}")
    endforeach()

    # The game loads DebugWindow.dll from its folder.
    add_custom_command(OUTPUT "${RTS_RUN_DIR}/DebugWindow.dll"
        COMMAND ${CMAKE_COMMAND} -E copy_if_different $<TARGET_FILE:c_debugwindow> "${RTS_RUN_DIR}/DebugWindow.dll"
        DEPENDS c_debugwindow
        VERBATIM
    )
    add_custom_target(${RTS_GAME_PREFIX}_debugwindow ALL DEPENDS "${RTS_RUN_DIR}/DebugWindow.dll")
endfunction()
