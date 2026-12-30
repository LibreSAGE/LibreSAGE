# The INI reader (INI.h), from GameEngine.dsp.
# It is built once, without a game's headers and without PreRTS.h. The parsers for
# the types of the game are in inihelp.cpp of the engine.
add_library(c_ini STATIC)

target_sources(c_ini PRIVATE
    INI.cpp
    INI.h
    INIException.h
)

# As in PreRTS.h: windows.h without winsock.h, which clashes with winsock2.h.
target_compile_definitions(c_ini PRIVATE WIN32_LEAN_AND_MEAN)

# The engine includes its headers as <ini/INI.h>.
target_include_directories(c_ini PUBLIC "${PROJECT_SOURCE_DIR}/Common/Libraries/Source")

target_link_libraries(c_ini PRIVATE rts_config c_file c_string c_xfer)

if(UNIX)
    # windows.h, for the reference counts of AsciiString.h.
    target_link_libraries(c_ini PRIVATE rts_d3d8)
endif()
