# The files of the game (File.h, FileSystem.h), from GameEngine.dsp: single files, files in memory
# and archives. It is built once, without a game's headers and without PreRTS.h. The functions
# that need the game are in filehelp.cpp of the engine, and the file systems of the platforms in
# GameEngineDevice.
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
)

# As in PreRTS.h: windows.h without winsock.h, which clashes with winsock2.h.
target_compile_definitions(c_file PRIVATE WIN32_LEAN_AND_MEAN)

target_link_libraries(c_file PRIVATE rts_config c_wwlib)

if(UNIX)
    # windows.h, for the reference counts of AsciiString.h.
    target_link_libraries(c_file PRIVATE rts_d3d8)
endif()
