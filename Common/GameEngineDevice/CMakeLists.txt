# The part of the engine devices that the games share, compiled by each game like
# Common/GameEngine.
set(sources
    Source/W3DDevice/GameLogic/W3DGameLogic.cpp
    Source/W3DDevice/Common/Thing/W3DModuleFactory.cpp
    Source/W3DDevice/Common/Thing/W3DThingFactory.cpp
    Source/W3DDevice/Common/System/W3DFunctionLexicon.cpp
    Source/W3DDevice/Common/System/W3DRadar.cpp
    Source/W3DDevice/Common/W3DConvert.cpp
    Source/W3DDevice/GameClient/Drawable/Draw/W3DDebrisDraw.cpp
    Source/W3DDevice/GameClient/Drawable/Draw/W3DDefaultDraw.cpp
    Source/W3DDevice/GameClient/Drawable/Draw/W3DDependencyModelDraw.cpp
    Source/W3DDevice/GameClient/Drawable/Draw/W3DOverlordTankDraw.cpp
    Source/W3DDevice/GameClient/Drawable/Draw/W3DPoliceCarDraw.cpp
    Source/W3DDevice/GameClient/Drawable/Draw/W3DProjectileStreamDraw.cpp
    Source/W3DDevice/GameClient/Drawable/Draw/W3DRopeDraw.cpp
    Source/W3DDevice/GameClient/Drawable/Draw/W3DScienceModelDraw.cpp
    Source/W3DDevice/GameClient/Drawable/Draw/W3DSupplyDraw.cpp
    Source/W3DDevice/GameClient/Drawable/Draw/W3DTankDraw.cpp
    Source/W3DDevice/GameClient/Drawable/Draw/W3DTankTruckDraw.cpp
    Source/W3DDevice/GameClient/Drawable/Draw/W3DTracerDraw.cpp
    Source/W3DDevice/GameClient/GUI/Gadget/W3DCheckBox.cpp
    Source/W3DDevice/GameClient/GUI/Gadget/W3DComboBox.cpp
    Source/W3DDevice/GameClient/GUI/Gadget/W3DHorizontalSlider.cpp
    Source/W3DDevice/GameClient/GUI/Gadget/W3DListBox.cpp
    Source/W3DDevice/GameClient/GUI/Gadget/W3DProgressBar.cpp
    Source/W3DDevice/GameClient/GUI/Gadget/W3DRadioButton.cpp
    Source/W3DDevice/GameClient/GUI/Gadget/W3DTabControl.cpp
    Source/W3DDevice/GameClient/GUI/Gadget/W3DTextEntry.cpp
    Source/W3DDevice/GameClient/GUI/Gadget/W3DVerticalSlider.cpp
    Source/W3DDevice/GameClient/GUI/GUICallbacks/W3DMainMenu.cpp
    Source/W3DDevice/GameClient/GUI/GUICallbacks/W3DControlBar.cpp
    Source/W3DDevice/GameClient/GUI/GUICallbacks/W3DMOTD.cpp
    Source/W3DDevice/GameClient/GUI/W3DGameFont.cpp
    Source/W3DDevice/GameClient/GUI/W3DGameWindow.cpp
    Source/W3DDevice/GameClient/GUI/W3DGameWindowManager.cpp
    Source/W3DDevice/GameClient/Shadow/W3DShadow.cpp
    Source/W3DDevice/GameClient/TileData.cpp
    Source/W3DDevice/GameClient/W3DAssetManagerExposed.cpp
    Source/W3DDevice/GameClient/W3DDebugDisplay.cpp
    Source/W3DDevice/GameClient/W3DDisplayString.cpp
    Source/W3DDevice/GameClient/W3DDynamicLight.cpp
    Source/W3DDevice/GameClient/W3DGranny.cpp
    Source/W3DDevice/GameClient/W3DInGameUI.cpp
    Source/W3DDevice/GameClient/W3DMouse.cpp
    Source/W3DDevice/GameClient/W3DPoly.cpp
    Source/W3DDevice/GameClient/W3DStatusCircle.cpp
    Source/W3DDevice/GameClient/W3DTerrainTracks.cpp
    Source/W3DDevice/GameClient/W3DVideoBuffer.cpp
    Source/W3DDevice/GameClient/W3DWebBrowser.cpp
    Source/Win32Device/Common/Win32CDManager.cpp
    Source/Win32Device/Common/Win32OSDisplay.cpp
    Source/Win32Device/GameClient/Win32DIKeyboard.cpp
    Source/Win32Device/GameClient/Win32Mouse.cpp
    Source/VideoDevice/Bink/BinkVideoPlayer.cpp
    Include/W3DDevice/GameLogic/W3DGameLogic.h
    Include/W3DDevice/GameLogic/W3DGhostObject.h
    Include/W3DDevice/GameLogic/W3DTerrainLogic.h
    Include/W3DDevice/Common/W3DConvert.h
    Include/W3DDevice/Common/W3DFunctionLexicon.h
    Include/W3DDevice/Common/W3DModuleFactory.h
    Include/W3DDevice/Common/W3DThingFactory.h
    Include/W3DDevice/GameClient/W3DAssetManagerExposed.h
    Include/W3DDevice/GameClient/Module/W3DDebrisDraw.h
    Include/W3DDevice/GameClient/Module/W3DDefaultDraw.h
    Include/W3DDevice/GameClient/Module/W3DDependencyModelDraw.h
    Include/W3DDevice/GameClient/Module/W3DLaserDraw.h
    Include/W3DDevice/GameClient/Module/W3DModelDraw.h
    Include/W3DDevice/GameClient/Module/W3DOverlordTankDraw.h
    Include/W3DDevice/GameClient/Module/W3DPoliceCarDraw.h
    Include/W3DDevice/GameClient/Module/W3DProjectileStreamDraw.h
    Include/W3DDevice/GameClient/Module/W3DRopeDraw.h
    Include/W3DDevice/GameClient/Module/W3DScienceModelDraw.h
    Include/W3DDevice/GameClient/Module/W3DSupplyDraw.h
    Include/W3DDevice/GameClient/Module/W3DTankDraw.h
    Include/W3DDevice/GameClient/Module/W3DTankTruckDraw.h
    Include/W3DDevice/GameClient/Module/W3DTracerDraw.h
    Include/W3DDevice/GameClient/Module/W3DTruckDraw.h
    Include/W3DDevice/GameClient/TileData.h
    Include/W3DDevice/GameClient/W3DBufferManager.h
    Include/W3DDevice/GameClient/W3DCustomEdging.h
    Include/W3DDevice/GameClient/W3DCustomScene.h
    Include/W3DDevice/GameClient/W3DDebugDisplay.h
    Include/W3DDevice/GameClient/W3DDebugIcons.h
    Include/W3DDevice/GameClient/W3DDisplayString.h
    Include/W3DDevice/GameClient/W3DFileSystem.h
    Include/W3DDevice/GameClient/W3DGadget.h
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
    Include/W3DDevice/GameClient/W3DShadow.h
    Include/W3DDevice/GameClient/W3DShroud.h
    Include/W3DDevice/GameClient/W3DStatusCircle.h
    Include/W3DDevice/GameClient/W3DTerrainTracks.h
    Include/W3DDevice/GameClient/W3DVideoBuffer.h
    Include/W3DDevice/GameClient/W3DVolumetricShadow.h
    Include/W3DDevice/GameClient/W3DWaterTracks.h
    Include/W3DDevice/GameClient/W3DWebBrowser.h
    Include/Win32Device/Common/Win32CDManager.h
    Include/Win32Device/Common/Win32GameEngine.h
    Include/Win32Device/GameClient/Win32DIKeyboard.h
    Include/Win32Device/GameClient/Win32Mouse.h
    Include/VideoDevice/Bink/BinkVideoPlayer.h
    Source/W3DDevice/GameLogic/W3DGhostObject.cpp
    Source/W3DDevice/GameLogic/W3DTerrainLogic.cpp
    Source/W3DDevice/GameClient/Drawable/Draw/W3DLaserDraw.cpp
    Source/W3DDevice/GameClient/Shadow/W3DBufferManager.cpp
    Source/W3DDevice/GameClient/W3DCustomEdging.cpp
    Source/W3DDevice/GameClient/W3DDebugIcons.cpp
    Source/Win32Device/Common/Win32GameEngine.cpp
    Include/W3DDevice/Common/W3DRadar.h
    Include/W3DDevice/GameClient/W3DBibBuffer.h
    Include/W3DDevice/GameClient/W3DDisplay.h
    Include/W3DDevice/GameClient/W3DDynamicLight.h
    Include/W3DDevice/GameClient/W3DGameClient.h
    Include/W3DDevice/GameClient/W3DScene.h
    Include/W3DDevice/GameClient/W3DWater.h
    Include/W3DDevice/GameClient/W3DWaypointBuffer.h
    Source/W3DDevice/GameClient/BaseHeightMap.cpp
    Source/W3DDevice/GameClient/Drawable/Draw/W3DPropDraw.cpp
    Source/W3DDevice/GameClient/Drawable/Draw/W3DTreeDraw.cpp
    Source/W3DDevice/GameClient/Drawable/Draw/W3DTruckDraw.cpp
    Source/W3DDevice/GameClient/FlatHeightMap.cpp
    Source/W3DDevice/GameClient/HeightMap.cpp
    Source/W3DDevice/GameClient/Shadow/W3DProjectedShadow.cpp
    Source/W3DDevice/GameClient/TerrainTex.cpp
    Source/W3DDevice/GameClient/W3DBridgeBuffer.cpp
    Source/W3DDevice/GameClient/W3DPropBuffer.cpp
    Source/W3DDevice/GameClient/W3DRoadBuffer.cpp
    Source/W3DDevice/GameClient/W3DShaderManager.cpp
    Source/W3DDevice/GameClient/W3DShroud.cpp
    Source/W3DDevice/GameClient/W3DSmudge.cpp
    Source/W3DDevice/GameClient/W3DTerrainBackground.cpp
    Source/W3DDevice/GameClient/W3DTerrainVisual.cpp
    Source/W3DDevice/GameClient/W3DTreeBuffer.cpp
    Source/W3DDevice/GameClient/Water/W3DWater.cpp
    Source/W3DDevice/GameClient/Water/W3DWaterTracks.cpp
    Source/W3DDevice/GameClient/WorldHeightMap.cpp
    Include/W3DDevice/GameClient/BaseHeightMap.h
    Include/W3DDevice/GameClient/FlatHeightMap.h
    Include/W3DDevice/GameClient/HeightMap.h
    Include/W3DDevice/GameClient/Module/W3DPropDraw.h
    Include/W3DDevice/GameClient/Module/W3DTreeDraw.h
    Include/W3DDevice/GameClient/TerrainTex.h
    Include/W3DDevice/GameClient/W3DAssetManager.h
    Include/W3DDevice/GameClient/W3DBridgeBuffer.h
    Include/W3DDevice/GameClient/W3DProjectedShadow.h
    Include/W3DDevice/GameClient/W3DPropBuffer.h
    Include/W3DDevice/GameClient/W3DRoadBuffer.h
    Include/W3DDevice/GameClient/W3DShaderManager.h
    Include/W3DDevice/GameClient/W3DSmudge.h
    Include/W3DDevice/GameClient/W3DTerrainBackground.h
    Include/W3DDevice/GameClient/W3DTerrainVisual.h
    Include/W3DDevice/GameClient/W3DTreeBuffer.h
    Include/W3DDevice/GameClient/WorldHeightMap.h
    Source/MilesAudioDevice/MilesAudioManager.cpp
    Source/W3DDevice/GameClient/GUI/Gadget/W3DPushButton.cpp
    Source/W3DDevice/GameClient/GUI/Gadget/W3DStaticText.cpp
    Source/W3DDevice/GameClient/W3DBibBuffer.cpp
    Source/W3DDevice/GameClient/W3DDisplayStringManager.cpp
    Source/W3DDevice/GameClient/W3DFileSystem.cpp
    Source/W3DDevice/GameClient/W3DGameClient.cpp
    Source/W3DDevice/GameClient/W3DSnow.cpp
    Source/W3DDevice/GameClient/W3DParticleSys.cpp
    Source/W3DDevice/GameClient/W3DView.cpp
    Source/W3DDevice/GameClient/camerashakesystem.cpp
    Include/MilesAudioDevice/MilesAudioManager.h
    Include/W3DDevice/GameClient/W3DDisplayStringManager.h
    Include/W3DDevice/GameClient/W3DSnow.h
    Include/W3DDevice/GameClient/W3DView.h
    Include/W3DDevice/GameClient/camerashakesystem.h
)

rts_add_shared_library(c_gameenginedevice ${sources})

# The devices with SDL3 (RTS_SDL3).
set(sources
    Source/SDL3Device/Common/SDL3CDManager.cpp
    Source/SDL3Device/Common/SDL3GameEngine.cpp
    Source/SDL3Device/Common/SDL3OSDisplay.cpp
    Source/SDL3Device/GameClient/SDL3AnimatedCursor.cpp
    Source/SDL3Device/GameClient/SDL3Keyboard.cpp
    Source/SDL3Device/GameClient/SDL3Mouse.cpp
    Include/SDL3Device/Common/SDL3CDManager.h
    Include/SDL3Device/Common/SDL3GameEngine.h
    Include/SDL3Device/GameClient/SDL3AnimatedCursor.h
    Include/SDL3Device/GameClient/SDL3GameClient.h
    Include/SDL3Device/GameClient/SDL3Keyboard.h
    Include/SDL3Device/GameClient/SDL3Mouse.h
)

rts_add_shared_library(c_sdl3device ${sources})

# Engine devices shared by the games with SDL3. The library with MiniAudio itself is here; the
# devices use the headers of the engine, so each game compiles them (rts_add_common_devices).
if(RTS_MINIAUDIO)
    add_library(c_miniaudio STATIC Source/MiniAudioDevice/miniaudio.c)
    target_include_directories(c_miniaudio SYSTEM PUBLIC ${MINIAUDIO_INCLUDE_DIR})
    # The same for the implementation and its users.
    target_compile_definitions(c_miniaudio PUBLIC MA_NO_ENCODING)
    if(UNIX)
        find_package(Threads REQUIRED)
        target_link_libraries(c_miniaudio PUBLIC Threads::Threads ${CMAKE_DL_LIBS} m)
    endif()
endif()

# Adds the sound (RTS_MINIAUDIO) and the videos (RTS_FFMPEG) to the devices of a game, instead of
# Miles and Bink.
function(rts_add_common_devices target)
    set(dir "${PROJECT_SOURCE_DIR}/Common/GameEngineDevice")
    if(NOT RTS_WIN32_X86 AND NOT (RTS_MINIAUDIO AND RTS_FFMPEG))
        message(FATAL_ERROR "The game needs RTS_MINIAUDIO and RTS_FFMPEG here: Miles and Bink exist only for 32-bit Windows.")
    endif()
    get_target_property(sources ${target} SOURCES)
    if(RTS_MINIAUDIO)
        list(FILTER sources EXCLUDE REGEX "/MilesAudioDevice/")
    endif()
    if(RTS_FFMPEG)
        list(FILTER sources EXCLUDE REGEX "/VideoDevice/Bink/")
    endif()
    set_property(TARGET ${target} PROPERTY SOURCES "${sources}")
    if(RTS_MINIAUDIO)
        target_sources(${target} PRIVATE
            ${dir}/Source/MiniAudioDevice/MiniAudioFileSystem.cpp
            ${dir}/Source/MiniAudioDevice/MiniAudioManager.cpp
            ${dir}/Source/MiniAudioDevice/MiniAudioStream.cpp
            ${dir}/Include/MiniAudioDevice/MiniAudioFileSystem.h
            ${dir}/Include/MiniAudioDevice/MiniAudioManager.h
            ${dir}/Include/MiniAudioDevice/MiniAudioStream.h
        )
        target_compile_definitions(${target} PUBLIC RTS_MINIAUDIO)
        target_link_libraries(${target} PRIVATE c_miniaudio)
    endif()
    if(RTS_FFMPEG)
        target_sources(${target} PRIVATE
            ${dir}/Source/VideoDevice/FFmpeg/FFmpegVideoPlayer.cpp
            ${dir}/Include/VideoDevice/FFmpeg/FFmpegVideoPlayer.h
        )
        target_compile_definitions(${target} PUBLIC RTS_FFMPEG)
        target_include_directories(${target} SYSTEM PRIVATE ${FFMPEG_INCLUDE_DIRS})
        target_link_directories(${target} PRIVATE ${FFMPEG_LIBRARY_DIRS})
        target_link_libraries(${target} PRIVATE ${FFMPEG_LIBRARIES})
    endif()
    target_include_directories(${target} PUBLIC ${dir}/Include)
endfunction()
