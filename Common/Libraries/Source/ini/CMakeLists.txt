# The INI reader (INI.h), from GameEngine.dsp.
# It is built once, without a game's headers and without PreRTS.h. The parsers for
# the types of the game are in inihelp.cpp of the engine, which also has strings and files.
add_library(c_ini STATIC)

target_sources(c_ini PRIVATE
    INI.cpp
)

# As in PreRTS.h: windows.h without winsock.h, which clashes with winsock2.h.
target_compile_definitions(c_ini PRIVATE WIN32_LEAN_AND_MEAN)

target_link_libraries(c_ini PRIVATE rts_config)

if(UNIX)
    # windows.h, for the reference counts of AsciiString.h.
    target_link_libraries(c_ini PRIVATE rts_d3d8)
endif()
