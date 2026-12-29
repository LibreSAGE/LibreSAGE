# Reads, writes and checksums the state of the game (Xfer.h), from GameEngine.dsp.
# It is built once, without a game's headers and without PreRTS.h. The functions for
# the types of the game are in xferhelp.cpp of the engine, which also has the strings.
add_library(c_xfer STATIC)

target_sources(c_xfer PRIVATE
    Xfer.cpp
    XferCRC.cpp
)

# As in PreRTS.h: windows.h without winsock.h, which clashes with winsock2.h.
target_compile_definitions(c_xfer PRIVATE WIN32_LEAN_AND_MEAN)

target_link_libraries(c_xfer PRIVATE rts_config c_wwmath c_wwlib)

if(UNIX)
    # windows.h, for the reference counts of AsciiString.h.
    target_link_libraries(c_xfer PRIVATE rts_d3d8)
endif()
