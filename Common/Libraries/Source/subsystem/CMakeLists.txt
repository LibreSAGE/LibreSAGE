# The base class of the subsystems and their list (SubsystemInterface.h), from GameEngine.dsp, and
# the files they load in The Battle for Middle-earth (SubsystemLegend.h).
# It is built once, without a game's headers and without PreRTS.h.
add_library(c_subsystem STATIC)

target_sources(c_subsystem PRIVATE
    SubsystemInterface.cpp
    SubsystemLegend.cpp
    SubsystemInterface.h
    SubsystemLegend.h
)

# As in PreRTS.h: windows.h without winsock.h, which clashes with winsock2.h.
target_compile_definitions(c_subsystem PRIVATE WIN32_LEAN_AND_MEAN)

# The engine includes its headers as <subsystem/SubsystemInterface.h>.
target_include_directories(c_subsystem PUBLIC "${PROJECT_SOURCE_DIR}/Common/Libraries/Source")

target_link_libraries(c_subsystem PRIVATE rts_config c_ini c_string c_memorypool)

if(UNIX)
    # windows.h, for the reference counts of AsciiString.h.
    target_link_libraries(c_subsystem PRIVATE rts_d3d8)
endif()
