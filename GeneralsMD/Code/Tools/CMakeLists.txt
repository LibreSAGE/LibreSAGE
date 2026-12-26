# The tools of Zero Hour, from their .dsp projects, without the 3ds Max plugins in WW3D/,
# and Renegade's W3D tools (wdump, W3DView), built with Zero Hour's WW3D2.
# They are put next to the game in RTS_RUN_DIR.

# Portable: built on every platform.
add_subdirectory(CRCDiff)
add_subdirectory(Compress)
add_subdirectory(assetcull)
add_subdirectory(buildVersionUpdate)
add_subdirectory(mangler)
add_subdirectory(matchbot)
add_subdirectory(timingTest)
add_subdirectory(versionUpdate)

# Not ported yet: Windows only.
if(WIN32)
    add_subdirectory(Autorun)
    add_subdirectory(Babylon)
    add_subdirectory(DebugWindow)
    add_subdirectory(GUIEdit)
    add_subdirectory(ImagePacker)
    add_subdirectory(Launcher)
    add_subdirectory(MapCacheBuilder)
    add_subdirectory(PATCHGET)
    add_subdirectory(ParticleEditor)
    add_subdirectory(W3DView)
    add_subdirectory(WorldBuilder)
    add_subdirectory(textureCompress)
    add_subdirectory(wdump)
    add_subdirectory(wolSetup)
endif()
