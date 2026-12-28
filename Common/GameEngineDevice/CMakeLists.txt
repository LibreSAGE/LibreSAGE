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

# Adds the sound (RTS_MINIAUDIO) to the SDL3 device of a game.
function(rts_add_common_devices target)
    set(dir "${PROJECT_SOURCE_DIR}/Common/GameEngineDevice")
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
    target_include_directories(${target} PUBLIC ${dir}/Include)
endfunction()
