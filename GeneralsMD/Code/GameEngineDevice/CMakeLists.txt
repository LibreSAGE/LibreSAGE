# Windows, W3D, Miles and Bink implementations of the engine devices (Zero Hour), from GameEngineDevice.dsp.
add_library(z_gameenginedevice STATIC)

target_sources(z_gameenginedevice PRIVATE
    Source/W3DDevice/GameLogic/W3DGameLogic.cpp
    Source/W3DDevice/GameLogic/W3DGhostObject.cpp
    Source/W3DDevice/GameLogic/W3DTerrainLogic.cpp
    Source/W3DDevice/Common/Thing/W3DModuleFactory.cpp
    Source/W3DDevice/Common/Thing/W3DThingFactory.cpp
    Source/W3DDevice/Common/System/W3DFunctionLexicon.cpp
    Source/W3DDevice/Common/System/W3DRadar.cpp
    Source/W3DDevice/Common/W3DConvert.cpp
    Source/W3DDevice/GameClient/Drawable/Draw/W3DDebrisDraw.cpp
    Source/W3DDevice/GameClient/Drawable/Draw/W3DDefaultDraw.cpp
    Source/W3DDevice/GameClient/Drawable/Draw/W3DDependencyModelDraw.cpp
    Source/W3DDevice/GameClient/Drawable/Draw/W3DLaserDraw.cpp
    Source/W3DDevice/GameClient/Drawable/Draw/W3DModelDraw.cpp
    Source/W3DDevice/GameClient/Drawable/Draw/W3DOverlordAircraftDraw.cpp
    Source/W3DDevice/GameClient/Drawable/Draw/W3DOverlordTankDraw.cpp
    Source/W3DDevice/GameClient/Drawable/Draw/W3DOverlordTruckDraw.cpp
    Source/W3DDevice/GameClient/Drawable/Draw/W3DPoliceCarDraw.cpp
    Source/W3DDevice/GameClient/Drawable/Draw/W3DProjectileStreamDraw.cpp
    Source/W3DDevice/GameClient/Drawable/Draw/W3DPropDraw.cpp
    Source/W3DDevice/GameClient/Drawable/Draw/W3DRopeDraw.cpp
    Source/W3DDevice/GameClient/Drawable/Draw/W3DScienceModelDraw.cpp
    Source/W3DDevice/GameClient/Drawable/Draw/W3DSupplyDraw.cpp
    Source/W3DDevice/GameClient/Drawable/Draw/W3DTankDraw.cpp
    Source/W3DDevice/GameClient/Drawable/Draw/W3DTankTruckDraw.cpp
    Source/W3DDevice/GameClient/Drawable/Draw/W3DTracerDraw.cpp
    Source/W3DDevice/GameClient/Drawable/Draw/W3DTreeDraw.cpp
    Source/W3DDevice/GameClient/Drawable/Draw/W3DTruckDraw.cpp
    Source/W3DDevice/GameClient/GUI/Gadget/W3DCheckBox.cpp
    Source/W3DDevice/GameClient/GUI/Gadget/W3DComboBox.cpp
    Source/W3DDevice/GameClient/GUI/Gadget/W3DHorizontalSlider.cpp
    Source/W3DDevice/GameClient/GUI/Gadget/W3DListBox.cpp
    Source/W3DDevice/GameClient/GUI/Gadget/W3DProgressBar.cpp
    Source/W3DDevice/GameClient/GUI/Gadget/W3DPushButton.cpp
    Source/W3DDevice/GameClient/GUI/Gadget/W3DRadioButton.cpp
    Source/W3DDevice/GameClient/GUI/Gadget/W3DStaticText.cpp
    Source/W3DDevice/GameClient/GUI/Gadget/W3DTabControl.cpp
    Source/W3DDevice/GameClient/GUI/Gadget/W3DTextEntry.cpp
    Source/W3DDevice/GameClient/GUI/Gadget/W3DVerticalSlider.cpp
    Source/W3DDevice/GameClient/GUI/GUICallbacks/W3DMainMenu.cpp
    Source/W3DDevice/GameClient/GUI/GUICallbacks/W3DControlBar.cpp
    Source/W3DDevice/GameClient/GUI/GUICallbacks/W3DMOTD.cpp
    Source/W3DDevice/GameClient/GUI/W3DGameFont.cpp
    Source/W3DDevice/GameClient/GUI/W3DGameWindow.cpp
    Source/W3DDevice/GameClient/GUI/W3DGameWindowManager.cpp
    Source/W3DDevice/GameClient/Water/W3DWater.cpp
    Source/W3DDevice/GameClient/Water/W3DWaterTracks.cpp
    Source/W3DDevice/GameClient/Shadow/W3DBufferManager.cpp
    Source/W3DDevice/GameClient/Shadow/W3DProjectedShadow.cpp
    Source/W3DDevice/GameClient/Shadow/W3DShadow.cpp
    Source/W3DDevice/GameClient/Shadow/W3DVolumetricShadow.cpp
    Source/W3DDevice/GameClient/BaseHeightMap.cpp
    Source/W3DDevice/GameClient/camerashakesystem.cpp
    Source/W3DDevice/GameClient/FlatHeightMap.cpp
    Source/W3DDevice/GameClient/HeightMap.cpp
    Source/W3DDevice/GameClient/TerrainTex.cpp
    Source/W3DDevice/GameClient/TileData.cpp
    Source/W3DDevice/GameClient/W3DAssetManager.cpp
    Source/W3DDevice/GameClient/W3DAssetManagerExposed.cpp
    Source/W3DDevice/GameClient/W3DBibBuffer.cpp
    Source/W3DDevice/GameClient/W3DBridgeBuffer.cpp
    Source/W3DDevice/GameClient/W3DCustomEdging.cpp
    Source/W3DDevice/GameClient/W3DDebugDisplay.cpp
    Source/W3DDevice/GameClient/W3DDebugIcons.cpp
    Source/W3DDevice/GameClient/W3DDisplay.cpp
    Source/W3DDevice/GameClient/W3DDisplayString.cpp
    Source/W3DDevice/GameClient/W3DDisplayStringManager.cpp
    Source/W3DDevice/GameClient/W3DDynamicLight.cpp
    Source/W3DDevice/GameClient/W3DFileSystem.cpp
    Source/W3DDevice/GameClient/W3DGameClient.cpp
    Source/W3DDevice/GameClient/W3DGranny.cpp
    Source/W3DDevice/GameClient/W3DInGameUI.cpp
    Source/W3DDevice/GameClient/W3DMouse.cpp
    Source/W3DDevice/GameClient/W3DParticleSys.cpp
    Source/W3DDevice/GameClient/W3DPoly.cpp
    Source/W3DDevice/GameClient/W3DPropBuffer.cpp
    Source/W3DDevice/GameClient/W3DRoadBuffer.cpp
    Source/W3DDevice/GameClient/W3DScene.cpp
    Source/W3DDevice/GameClient/W3DShaderManager.cpp
    Source/W3DDevice/GameClient/W3DShroud.cpp
    Source/W3DDevice/GameClient/W3DSmudge.cpp
    Source/W3DDevice/GameClient/W3DSnow.cpp
    Source/W3DDevice/GameClient/W3DStatusCircle.cpp
    Source/W3DDevice/GameClient/W3DTerrainBackground.cpp
    Source/W3DDevice/GameClient/W3DTerrainTracks.cpp
    Source/W3DDevice/GameClient/W3DTerrainVisual.cpp
    Source/W3DDevice/GameClient/W3DTreeBuffer.cpp
    Source/W3DDevice/GameClient/W3DVideoBuffer.cpp
    Source/W3DDevice/GameClient/W3DView.cpp
    Source/W3DDevice/GameClient/W3dWaypointBuffer.cpp
    Source/W3DDevice/GameClient/W3DWebBrowser.cpp
    Source/W3DDevice/GameClient/WorldHeightMap.cpp
    Source/Win32Device/Common/Win32BIGFile.cpp
    Source/Win32Device/Common/Win32BIGFileSystem.cpp
    Source/Win32Device/Common/Win32CDManager.cpp
    Source/Win32Device/Common/Win32GameEngine.cpp
    Source/Win32Device/Common/Win32LocalFile.cpp
    Source/Win32Device/Common/Win32LocalFileSystem.cpp
    Source/Win32Device/Common/Win32OSDisplay.cpp
    Source/Win32Device/GameClient/Win32DIKeyboard.cpp
    Source/Win32Device/GameClient/Win32Mouse.cpp
    Source/VideoDevice/Bink/BinkVideoPlayer.cpp
    Source/MilesAudioDevice/MilesAudioManager.cpp
    Include/W3DDevice/GameLogic/W3DGameLogic.h
    Include/W3DDevice/GameLogic/W3DGhostObject.h
    Include/W3DDevice/GameLogic/W3DTerrainLogic.h
    Include/W3DDevice/Common/W3DConvert.h
    Include/W3DDevice/Common/W3DFunctionLexicon.h
    Include/W3DDevice/Common/W3DModuleFactory.h
    Include/W3DDevice/Common/W3DRadar.h
    Include/W3DDevice/Common/W3DThingFactory.h
    Include/W3DDevice/GameClient/W3DAssetManagerExposed.h
    Include/W3DDevice/GameClient/Module/W3DDebrisDraw.h
    Include/W3DDevice/GameClient/Module/W3DDefaultDraw.h
    Include/W3DDevice/GameClient/Module/W3DDependencyModelDraw.h
    Include/W3DDevice/GameClient/Module/W3DLaserDraw.h
    Include/W3DDevice/GameClient/Module/W3DModelDraw.h
    Include/W3DDevice/GameClient/Module/W3DOverlordAircraftDraw.h
    Include/W3DDevice/GameClient/Module/W3DOverlordTankDraw.h
    Include/W3DDevice/GameClient/Module/W3DOverlordTruckDraw.h
    Include/W3DDevice/GameClient/Module/W3DPoliceCarDraw.h
    Include/W3DDevice/GameClient/Module/W3DProjectileStreamDraw.h
    Include/W3DDevice/GameClient/Module/W3DPropDraw.h
    Include/W3DDevice/GameClient/Module/W3DRopeDraw.h
    Include/W3DDevice/GameClient/Module/W3DScienceModelDraw.h
    Include/W3DDevice/GameClient/Module/W3DSupplyDraw.h
    Include/W3DDevice/GameClient/Module/W3DTankDraw.h
    Include/W3DDevice/GameClient/Module/W3DTankTruckDraw.h
    Include/W3DDevice/GameClient/Module/W3DTracerDraw.h
    Include/W3DDevice/GameClient/Module/W3DTreeDraw.h
    Include/W3DDevice/GameClient/Module/W3DTruckDraw.h
    Include/W3DDevice/GameClient/BaseHeightMap.h
    Include/W3DDevice/GameClient/camerashakesystem.h
    Include/W3DDevice/GameClient/FlatHeightMap.h
    Include/W3DDevice/GameClient/HeightMap.h
    Include/W3DDevice/GameClient/TerrainTex.h
    Include/W3DDevice/GameClient/TileData.h
    Include/W3DDevice/GameClient/W3DAssetManager.h
    Include/W3DDevice/GameClient/W3DBibBuffer.h
    Include/W3DDevice/GameClient/W3DBridgeBuffer.h
    Include/W3DDevice/GameClient/W3DBufferManager.h
    Include/W3DDevice/GameClient/W3DCustomEdging.h
    Include/W3DDevice/GameClient/W3DCustomScene.h
    Include/W3DDevice/GameClient/W3DDebugDisplay.h
    Include/W3DDevice/GameClient/W3DDebugIcons.h
    Include/W3DDevice/GameClient/W3DDisplay.h
    Include/W3DDevice/GameClient/W3DDisplayString.h
    Include/W3DDevice/GameClient/W3DDisplayStringManager.h
    Include/W3DDevice/GameClient/W3DDynamicLight.h
    Include/W3DDevice/GameClient/W3DFileSystem.h
    Include/W3DDevice/GameClient/W3DGadget.h
    Include/W3DDevice/GameClient/W3DGameClient.h
    Include/W3DDevice/GameClient/W3DGameFont.h
    Include/W3DDevice/GameClient/W3DGameWindow.h
    Include/W3DDevice/GameClient/W3DGameWindowManager.h
    Include/W3DDevice/GameClient/W3DGranny.h
    Include/W3DDevice/GameClient/W3DGUICallbacks.h
    Include/W3DDevice/GameClient/W3DInGameUI.h
    Include/W3DDevice/GameClient/W3DMirror.h
    Include/W3DDevice/GameClient/W3DMouse.h
    Include/W3DDevice/GameClient/W3DParticleSys.h
    Include/W3DDevice/GameClient/W3DPoly.h
    Include/W3DDevice/GameClient/W3DProjectedShadow.h
    Include/W3DDevice/GameClient/W3DRoadBuffer.h
    Include/W3DDevice/GameClient/W3DScene.h
    Include/W3DDevice/GameClient/W3DShaderManager.h
    Include/W3DDevice/GameClient/W3DShadow.h
    Include/W3DDevice/GameClient/W3DShroud.h
    Include/W3DDevice/GameClient/W3DSmudge.h
    Include/W3DDevice/GameClient/W3DSnow.h
    Include/W3DDevice/GameClient/W3DStatusCircle.h
    Include/W3DDevice/GameClient/W3DTerrainBackground.h
    Include/W3DDevice/GameClient/W3DTerrainTracks.h
    Include/W3DDevice/GameClient/W3DTerrainVisual.h
    Include/W3DDevice/GameClient/W3DTreeBuffer.h
    Include/W3DDevice/GameClient/W3DVideoBuffer.h
    Include/W3DDevice/GameClient/W3DView.h
    Include/W3DDevice/GameClient/W3DVolumetricShadow.h
    Include/W3DDevice/GameClient/W3DWater.h
    Include/W3DDevice/GameClient/W3DWaterTracks.h
    Include/W3DDevice/GameClient/W3DWaypointBuffer.h
    Include/W3DDevice/GameClient/W3DWebBrowser.h
    Include/W3DDevice/GameClient/WorldHeightMap.h
    Include/W3DDevice/GameClient/W3DPropBuffer.h
    Include/Win32Device/Common/Win32BIGFile.h
    Include/Win32Device/Common/Win32BIGFileSystem.h
    Include/Win32Device/Common/Win32CDManager.h
    Include/Win32Device/Common/Win32GameEngine.h
    Include/Win32Device/Common/Win32LocalFile.h
    Include/Win32Device/Common/Win32LocalFileSystem.h
    Include/Win32Device/GameClient/Win32DIKeyboard.h
    Include/Win32Device/GameClient/Win32Mouse.h
    Include/VideoDevice/Bink/BinkVideoPlayer.h
    Include/MilesAudioDevice/MilesAudioManager.h
)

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
        Source/SDL3Device/Common/SDL3BIGFile.cpp
        Source/SDL3Device/Common/SDL3BIGFileSystem.cpp
        Source/SDL3Device/Common/SDL3CDManager.cpp
        Source/SDL3Device/Common/SDL3GameEngine.cpp
        Source/SDL3Device/Common/SDL3LocalFile.cpp
        Source/SDL3Device/Common/SDL3LocalFileSystem.cpp
        Source/SDL3Device/Common/SDL3OSDisplay.cpp
        Source/SDL3Device/GameClient/SDL3AnimatedCursor.cpp
        Source/SDL3Device/GameClient/SDL3Keyboard.cpp
        Source/SDL3Device/GameClient/SDL3Mouse.cpp
        Include/SDL3Device/Common/SDL3BIGFile.h
        Include/SDL3Device/Common/SDL3BIGFileSystem.h
        Include/SDL3Device/Common/SDL3CDManager.h
        Include/SDL3Device/Common/SDL3GameEngine.h
        Include/SDL3Device/Common/SDL3LocalFile.h
        Include/SDL3Device/Common/SDL3LocalFileSystem.h
        Include/SDL3Device/GameClient/SDL3AnimatedCursor.h
        Include/SDL3Device/GameClient/SDL3GameClient.h
        Include/SDL3Device/GameClient/SDL3Keyboard.h
        Include/SDL3Device/GameClient/SDL3Mouse.h
    )
    target_link_libraries(z_sdl3device
        PUBLIC
            z_gameenginedevice
            SDL3::SDL3
        PRIVATE
            rts_config
    )
    rts_add_common_devices(z_sdl3device)
endif()
