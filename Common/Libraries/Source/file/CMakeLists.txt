# The files of the game (File.h, FileSystem.h), from GameEngine.dsp: single files, files in memory
# and archives, with Win32 and with SDL3 (RTS_SDL3). It is built once, without a game's headers
# and without PreRTS.h. The functions that need the game are in filehelp.cpp of the engine.
add_library(c_file STATIC)

target_sources(c_file PRIVATE
    ArchiveFile.cpp
    ArchiveFileSystem.cpp
    File.cpp
    FileSystem.cpp
    LocalFile.cpp
    LocalFileSystem.cpp
    RAMFile.cpp
    StreamingArchiveFile.cpp
    StreamingArchiveFile.h
)

if(WIN32)
    target_sources(c_file PRIVATE
        Win32BIGFile.cpp
        Win32BIGFileSystem.cpp
        Win32LocalFile.cpp
        Win32LocalFileSystem.cpp
    )
endif()

if(RTS_SDL3)
    target_sources(c_file PRIVATE
        SDL3BIGFile.cpp
        SDL3BIGFileSystem.cpp
        SDL3LocalFile.cpp
        SDL3LocalFileSystem.cpp
    )
    target_link_libraries(c_file PRIVATE SDL3::SDL3)
endif()

# The headers of the Win32 and SDL3 classes.
target_include_directories(c_file PRIVATE "${PROJECT_SOURCE_DIR}/Common/GameEngineDevice/Include")

# As in PreRTS.h: windows.h without winsock.h, which clashes with winsock2.h.
target_compile_definitions(c_file PRIVATE WIN32_LEAN_AND_MEAN)

target_link_libraries(c_file PRIVATE rts_config c_string c_wwlib)

if(UNIX)
    # windows.h, for the reference counts of AsciiString.h.
    target_link_libraries(c_file PRIVATE rts_d3d8)
endif()
