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

# Adds the sound (RTS_MINIAUDIO) and the videos (RTS_FFMPEG) to the SDL3 device of a game.
function(rts_add_common_devices target)
    set(dir "${PROJECT_SOURCE_DIR}/Common/GameEngineDevice")
    if(UNIX AND NOT (RTS_MINIAUDIO AND RTS_FFMPEG))
        message(FATAL_ERROR "The game needs RTS_MINIAUDIO and RTS_FFMPEG here: Miles and Bink exist only for Windows.")
    endif()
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
