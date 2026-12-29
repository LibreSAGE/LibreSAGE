# The strings of the game (AsciiString.h, UnicodeString.h), from GameEngine.dsp.
# It is built once, without a game's headers and without PreRTS.h. The memory allocator and the
# critical sections are in the engine.
add_library(c_string STATIC)

target_sources(c_string PRIVATE
    AsciiString.cpp
    UnicodeString.cpp
)

# As in PreRTS.h: windows.h without winsock.h, which clashes with winsock2.h.
target_compile_definitions(c_string PRIVATE WIN32_LEAN_AND_MEAN)

target_link_libraries(c_string PRIVATE rts_config c_wwlib)

if(UNIX)
    # windows.h, for the reference counts of AsciiString.h.
    target_link_libraries(c_string PRIVATE rts_d3d8)
endif()
