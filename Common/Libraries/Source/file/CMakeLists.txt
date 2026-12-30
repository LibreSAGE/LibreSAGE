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
    ArchiveFile.h
    ArchiveFileSystem.h
    File.h
    FileSystem.h
    LocalFile.h
    LocalFileSystem.h
    RAMFile.h
    StreamingArchiveFile.h
)

if(WIN32)
    target_sources(c_file PRIVATE
        Win32BIGFile.cpp
        Win32BIGFileSystem.cpp
        Win32LocalFile.cpp
        Win32LocalFileSystem.cpp
        Win32BIGFile.h
        Win32BIGFileSystem.h
        Win32LocalFile.h
        Win32LocalFileSystem.h
    )
endif()

if(RTS_SDL3)
    target_sources(c_file PRIVATE
        SDL3BIGFile.cpp
        SDL3BIGFileSystem.cpp
        SDL3LocalFile.cpp
        SDL3LocalFileSystem.cpp
        SDL3BIGFile.h
        SDL3BIGFileSystem.h
        SDL3LocalFile.h
        SDL3LocalFileSystem.h
    )
    target_link_libraries(c_file PRIVATE SDL3::SDL3)
endif()

# As in PreRTS.h: windows.h without winsock.h, which clashes with winsock2.h.
target_compile_definitions(c_file PRIVATE WIN32_LEAN_AND_MEAN)

# The engine includes its headers as <file/File.h>.
target_include_directories(c_file PUBLIC "${PROJECT_SOURCE_DIR}/Common/Libraries/Source")

target_link_libraries(c_file PRIVATE rts_config c_subsystem c_string c_memorypool c_wwlib)

if(UNIX)
    # windows.h, for the reference counts of AsciiString.h.
    target_link_libraries(c_file PRIVATE rts_d3d8)
endif()
