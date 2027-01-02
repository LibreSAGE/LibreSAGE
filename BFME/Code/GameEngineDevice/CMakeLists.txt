# Windows, W3D, Miles and Bink implementations of the engine devices (The Battle for Middle-earth).
add_library(b_gameenginedevice STATIC)

# The sources and headers the games share (Common/GameEngineDevice).
rts_add_shared_sources(b_gameenginedevice c_gameenginedevice)

# Zero Hour's version of the files that differ between the games, as in GameEngine.
set(zerohour "${PROJECT_SOURCE_DIR}/GeneralsMD/Code")
target_sources(b_gameenginedevice PRIVATE
    "${zerohour}/GameEngineDevice/Source/W3DDevice/GameClient/Drawable/Draw/W3DModelDraw.cpp"
    "${zerohour}/GameEngineDevice/Source/W3DDevice/GameClient/Shadow/W3DVolumetricShadow.cpp"
    "${zerohour}/GameEngineDevice/Source/W3DDevice/GameClient/W3DAssetManager.cpp"
    "${zerohour}/GameEngineDevice/Source/W3DDevice/GameClient/W3DDisplay.cpp"
    "${zerohour}/GameEngineDevice/Source/W3DDevice/GameClient/W3DScene.cpp"
    "${zerohour}/GameEngineDevice/Source/W3DDevice/GameClient/W3dWaypointBuffer.cpp"
)
target_include_directories(b_gameenginedevice PUBLIC "${zerohour}/GameEngineDevice/Include")

# The files only The Battle for Middle-earth has. Its headers are next to the sources.
target_sources(b_gameenginedevice PRIVATE
    Source/W3DDevice/GameClient/Drawable/W3DBuffDraw.cpp
    Source/W3DDevice/GameClient/Drawable/W3DBuffDraw.h
    Source/W3DDevice/GameClient/Drawable/W3DFloorDraw.cpp
    Source/W3DDevice/GameClient/Drawable/W3DFloorDraw.h
    Source/W3DDevice/GameClient/Drawable/W3DHordeModelDraw.cpp
    Source/W3DDevice/GameClient/Drawable/W3DHordeModelDraw.h
    Source/W3DDevice/GameClient/Drawable/W3DLightDraw.cpp
    Source/W3DDevice/GameClient/Drawable/W3DLightDraw.h
    Source/W3DDevice/GameClient/Drawable/W3DQuadrupedDraw.cpp
    Source/W3DDevice/GameClient/Drawable/W3DQuadrupedDraw.h
    Source/W3DDevice/GameClient/Drawable/W3DScriptedModelDraw.cpp
    Source/W3DDevice/GameClient/Drawable/W3DScriptedModelDraw.h
    Source/W3DDevice/GameClient/Drawable/W3DStreakDraw.cpp
    Source/W3DDevice/GameClient/Drawable/W3DStreakDraw.h
    Source/W3DDevice/GameClient/GUI/W3DAptAux.cpp
    Source/W3DDevice/GameClient/GUI/W3DAptAux.h
    Source/W3DDevice/GameClient/GUI/W3DAptRenderer.cpp
    Source/W3DDevice/GameClient/GUI/W3DAptRenderer.h
)
target_include_directories(b_gameenginedevice PUBLIC Source)

target_include_directories(b_gameenginedevice PRIVATE
    "${PROJECT_SOURCE_DIR}/Common/Main"
)

# WIN32_LEAN_AND_MEAN: <windows.h> without the parts nothing here uses, which takes half the
# time to compile.
target_compile_definitions(b_gameenginedevice PRIVATE
    _LIB
    _MBCS
    WIN32_LEAN_AND_MEAN
)

target_link_libraries(b_gameenginedevice
    PUBLIC
        b_gameengine
        c_ww3d2
        c_wwlib
        c_wwdebug
        c_wwmath
        c_wwsaveload
        rts_d3d8
        $<TARGET_NAME_IF_EXISTS:miles-sdk-stub::mss32>
        $<TARGET_NAME_IF_EXISTS:bink-sdk-stub::binkw32>
    PRIVATE
        rts_config
        c_apt
        c_compression
        $<$<BOOL:${WIN32}>:c_eabrowserdispatch>
        nbench::benchmark
)

# Unix: only the renderer. The other devices are those of SDL3 below.
if(UNIX)
    get_target_property(sources b_gameenginedevice SOURCES)
    list(FILTER sources EXCLUDE REGEX "/(Win32Device|Bink|MilesAudioDevice)/|W3DWebBrowser|W3DMouse")
    set_property(TARGET b_gameenginedevice PROPERTY SOURCES "${sources}")
endif()

# The sound and the videos, also for the SDL3 device: MiniAudio and FFmpeg (RTS_MINIAUDIO,
# RTS_FFMPEG) instead of Miles and Bink.
rts_add_common_devices(b_gameenginedevice)

# Benchmark.h declares the function of the Benchmark library (nbench). Both games
# include it as Zero Hour's copy spells it.
target_include_directories(b_gameenginedevice PRIVATE "${PROJECT_SOURCE_DIR}/Common/Libraries/Source/Benchmark")

# The library names of the original project.
set_target_properties(b_gameenginedevice PROPERTIES
    OUTPUT_NAME GameEngineDevice
    OUTPUT_NAME_DEBUG GameEngineDeviceDebug
    OUTPUT_NAME_INTERNAL GameEngineDeviceInternal
)

# VC6 code generation as in the original project (automatic precompiled headers).
rts_target_vc6_auto_pch(b_gameenginedevice)

# The window, the input and the files through SDL3 (RTS_SDL3).
if(RTS_SDL3)
    add_library(b_sdl3device STATIC)
    target_link_libraries(b_sdl3device
        PUBLIC
            b_gameenginedevice
            SDL3::SDL3
        PRIVATE
            rts_config
    )
    rts_add_shared_sources(b_sdl3device c_sdl3device)
endif()
