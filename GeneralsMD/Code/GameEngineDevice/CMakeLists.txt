# Windows, W3D, Miles and Bink implementations of the engine devices (Zero Hour), from GameEngineDevice.dsp.
add_library(z_gameenginedevice STATIC)

target_sources(z_gameenginedevice PRIVATE
    Source/W3DDevice/GameLogic/W3DGhostObject.cpp
    Source/W3DDevice/GameLogic/W3DTerrainLogic.cpp
    Source/W3DDevice/Common/Thing/W3DModuleFactory.cpp
    Source/W3DDevice/Common/System/W3DRadar.cpp
    Source/W3DDevice/GameClient/Drawable/Draw/W3DDependencyModelDraw.cpp
    Source/W3DDevice/GameClient/Drawable/Draw/W3DLaserDraw.cpp
    Source/W3DDevice/GameClient/Drawable/Draw/W3DModelDraw.cpp
    Source/W3DDevice/GameClient/Drawable/Draw/W3DOverlordAircraftDraw.cpp
    Source/W3DDevice/GameClient/Drawable/Draw/W3DOverlordTruckDraw.cpp
    Source/W3DDevice/GameClient/Drawable/Draw/W3DPropDraw.cpp
    Source/W3DDevice/GameClient/Drawable/Draw/W3DTreeDraw.cpp
    Source/W3DDevice/GameClient/Drawable/Draw/W3DTruckDraw.cpp
    Source/W3DDevice/GameClient/GUI/Gadget/W3DPushButton.cpp
    Source/W3DDevice/GameClient/GUI/Gadget/W3DStaticText.cpp
    Source/W3DDevice/GameClient/Water/W3DWater.cpp
    Source/W3DDevice/GameClient/Water/W3DWaterTracks.cpp
    Source/W3DDevice/GameClient/Shadow/W3DBufferManager.cpp
    Source/W3DDevice/GameClient/Shadow/W3DProjectedShadow.cpp
    Source/W3DDevice/GameClient/Shadow/W3DVolumetricShadow.cpp
    Source/W3DDevice/GameClient/BaseHeightMap.cpp
    Source/W3DDevice/GameClient/camerashakesystem.cpp
    Source/W3DDevice/GameClient/FlatHeightMap.cpp
    Source/W3DDevice/GameClient/HeightMap.cpp
    Source/W3DDevice/GameClient/TerrainTex.cpp
    Source/W3DDevice/GameClient/W3DAssetManager.cpp
    Source/W3DDevice/GameClient/W3DBibBuffer.cpp
    Source/W3DDevice/GameClient/W3DBridgeBuffer.cpp
    Source/W3DDevice/GameClient/W3DCustomEdging.cpp
    Source/W3DDevice/GameClient/W3DDebugIcons.cpp
    Source/W3DDevice/GameClient/W3DDisplay.cpp
    Source/W3DDevice/GameClient/W3DDisplayStringManager.cpp
    Source/W3DDevice/GameClient/W3DFileSystem.cpp
    Source/W3DDevice/GameClient/W3DGameClient.cpp
    Source/W3DDevice/GameClient/W3DParticleSys.cpp
    Source/W3DDevice/GameClient/W3DPropBuffer.cpp
    Source/W3DDevice/GameClient/W3DRoadBuffer.cpp
    Source/W3DDevice/GameClient/W3DScene.cpp
    Source/W3DDevice/GameClient/W3DShaderManager.cpp
    Source/W3DDevice/GameClient/W3DShroud.cpp
    Source/W3DDevice/GameClient/W3DSmudge.cpp
    Source/W3DDevice/GameClient/W3DSnow.cpp
    Source/W3DDevice/GameClient/W3DTerrainBackground.cpp
    Source/W3DDevice/GameClient/W3DTerrainVisual.cpp
    Source/W3DDevice/GameClient/W3DTreeBuffer.cpp
    Source/W3DDevice/GameClient/W3DView.cpp
    Source/W3DDevice/GameClient/W3dWaypointBuffer.cpp
    Source/W3DDevice/GameClient/WorldHeightMap.cpp
    Source/Win32Device/Common/Win32BIGFileSystem.cpp
    Source/Win32Device/Common/Win32GameEngine.cpp
    Source/Win32Device/Common/Win32LocalFileSystem.cpp
    Source/Win32Device/GameClient/Win32Mouse.cpp
    Source/MilesAudioDevice/MilesAudioManager.cpp
    Include/W3DDevice/Common/W3DRadar.h
    Include/W3DDevice/GameClient/Module/W3DModelDraw.h
    Include/W3DDevice/GameClient/Module/W3DOverlordAircraftDraw.h
    Include/W3DDevice/GameClient/Module/W3DOverlordTruckDraw.h
    Include/W3DDevice/GameClient/Module/W3DPropDraw.h
    Include/W3DDevice/GameClient/Module/W3DTreeDraw.h
    Include/W3DDevice/GameClient/BaseHeightMap.h
    Include/W3DDevice/GameClient/camerashakesystem.h
    Include/W3DDevice/GameClient/FlatHeightMap.h
    Include/W3DDevice/GameClient/HeightMap.h
    Include/W3DDevice/GameClient/TerrainTex.h
    Include/W3DDevice/GameClient/W3DAssetManager.h
    Include/W3DDevice/GameClient/W3DBibBuffer.h
    Include/W3DDevice/GameClient/W3DBridgeBuffer.h
    Include/W3DDevice/GameClient/W3DDisplay.h
    Include/W3DDevice/GameClient/W3DDisplayStringManager.h
    Include/W3DDevice/GameClient/W3DDynamicLight.h
    Include/W3DDevice/GameClient/W3DGameClient.h
    Include/W3DDevice/GameClient/W3DProjectedShadow.h
    Include/W3DDevice/GameClient/W3DRoadBuffer.h
    Include/W3DDevice/GameClient/W3DScene.h
    Include/W3DDevice/GameClient/W3DShaderManager.h
    Include/W3DDevice/GameClient/W3DSmudge.h
    Include/W3DDevice/GameClient/W3DSnow.h
    Include/W3DDevice/GameClient/W3DTerrainBackground.h
    Include/W3DDevice/GameClient/W3DTerrainVisual.h
    Include/W3DDevice/GameClient/W3DTreeBuffer.h
    Include/W3DDevice/GameClient/W3DView.h
    Include/W3DDevice/GameClient/W3DWater.h
    Include/W3DDevice/GameClient/W3DWaypointBuffer.h
    Include/W3DDevice/GameClient/WorldHeightMap.h
    Include/W3DDevice/GameClient/W3DPropBuffer.h
    Include/Win32Device/Common/Win32BIGFileSystem.h
    Include/MilesAudioDevice/MilesAudioManager.h
)

# The sources and headers both games share (Common/GameEngineDevice).
rts_add_shared_sources(z_gameenginedevice c_gameenginedevice)

target_include_directories(z_gameenginedevice PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/Include
)

target_include_directories(z_gameenginedevice PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/../Main
)

target_compile_definitions(z_gameenginedevice PRIVATE
    _LIB
    _MBCS
)

target_link_libraries(z_gameenginedevice
    PUBLIC
        z_gameengine
        c_ww3d2
        c_wwlib
        c_wwdebug
        c_wwmath
        c_wwsaveload
        $<$<BOOL:${WIN32}>:min-dx8-sdk::dx8>
        $<$<BOOL:${UNIX}>:rts_d3d8>
        $<$<BOOL:${WIN32}>:miles-sdk-stub::mss32>
        $<$<BOOL:${WIN32}>:bink-sdk-stub::binkw32>
    PRIVATE
        rts_config
        c_compression
        $<$<BOOL:${WIN32}>:c_eabrowserdispatch>
        nbench::benchmark
)

# Unix: only the renderer. The other devices are those of SDL3, MiniAudio and FFmpeg below.
if(UNIX)
    get_target_property(sources z_gameenginedevice SOURCES)
    list(FILTER sources EXCLUDE REGEX "/(Win32Device|Bink|MilesAudioDevice)/|W3DWebBrowser|W3DMouse")
    set_property(TARGET z_gameenginedevice PROPERTY SOURCES "${sources}")
endif()

# Benchmark.h declares the function of the Benchmark library (nbench). Both games
# include it as Zero Hour's copy spells it.
target_include_directories(z_gameenginedevice PRIVATE "${PROJECT_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/Benchmark")

# The library names of the original project.
set_target_properties(z_gameenginedevice PROPERTIES
    OUTPUT_NAME GameEngineDevice
    OUTPUT_NAME_DEBUG GameEngineDeviceDebug
    OUTPUT_NAME_INTERNAL GameEngineDeviceInternal
)

# VC6 code generation as in the original project (automatic precompiled headers).
rts_target_vc6_auto_pch(z_gameenginedevice)

# The D3D8 vertex and pixel shaders, assembled with nvasm (nvasm-stub, a Windows program)
# into the game's run directory. Elsewhere the game takes them from its data (Shaders*.big).
set(shaders
    Source/W3DDevice/GameClient/Water/wave.nvp wave.pso
    Source/W3DDevice/GameClient/Water/wave.nvv wave.vso
    Source/W3DDevice/GameClient/Shaders/invmonochrome.nvp Shaders/invmonochrome.pso
    Source/W3DDevice/GameClient/Shaders/monochrome.nvp Shaders/monochrome.pso
    Source/W3DDevice/GameClient/Shaders/motionblur.nvp Shaders/motionblur.pso
    Source/W3DDevice/GameClient/Shaders/MotionBlur.nvv Shaders/MotionBlur.vso
    Source/W3DDevice/GameClient/Shaders/roadnoise2.nvp Shaders/roadnoise2.pso
    Source/W3DDevice/GameClient/Shaders/terrain.nvp Shaders/terrain.pso
    Source/W3DDevice/GameClient/Shaders/terrainnoise.nvp Shaders/terrainnoise.pso
    Source/W3DDevice/GameClient/Shaders/terrainnoise2.nvp Shaders/terrainnoise2.pso
    Source/W3DDevice/GameClient/Shaders/Trees.nvp Shaders/Trees.pso
    Source/W3DDevice/GameClient/Shaders/Trees.nvv Shaders/Trees.vso
)
if(NOT WIN32)
    set(shaders)
endif()
while(shaders)
    list(POP_FRONT shaders source output)
    add_custom_command(
        OUTPUT ${RTS_RUN_DIR}/${output}
        COMMAND ${CMAKE_CROSSCOMPILING_EMULATOR} $<TARGET_FILE:nvasm-stub::nvasm>
                -d ${CMAKE_CURRENT_SOURCE_DIR}/${source} ${RTS_RUN_DIR}/${output}
        MAIN_DEPENDENCY ${source}
        DEPENDS $<TARGET_FILE:nvasm-stub::nvasm>
        VERBATIM
    )
    target_sources(z_gameenginedevice PRIVATE ${RTS_RUN_DIR}/${output})
endwhile()

# The window, the input and the files through SDL3 (RTS_SDL3), for the SDL3 main of the game:
# the same engine as the Win32 devices above, which stay as they are.
if(RTS_SDL3)
    add_library(z_sdl3device STATIC
        Source/SDL3Device/Common/SDL3BIGFileSystem.cpp
        Source/SDL3Device/Common/SDL3GameEngine.cpp
        Include/SDL3Device/Common/SDL3BIGFileSystem.h
    )
    target_link_libraries(z_sdl3device
        PUBLIC
            z_gameenginedevice
            SDL3::SDL3
        PRIVATE
            rts_config
    )
    rts_add_shared_sources(z_sdl3device c_sdl3device)
    rts_add_common_devices(z_sdl3device)
endif()
