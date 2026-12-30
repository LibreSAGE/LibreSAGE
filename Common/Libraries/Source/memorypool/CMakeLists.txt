# The memory pools and the global operator new and delete of the game (GameMemory.h), from
# GameEngine.dsp. It is built once, without a game's headers and without PreRTS.h. The sizes of
# the pools and the settings of each game are in MemoryInit.cpp of its engine.
add_library(c_memorypool STATIC)

target_sources(c_memorypool PRIVATE
    GameMemory.cpp
    GameMemory.h
)

# As in PreRTS.h: windows.h without winsock.h, which clashes with winsock2.h.
target_compile_definitions(c_memorypool PRIVATE WIN32_LEAN_AND_MEAN)

# The engine includes its headers as <memorypool/GameMemory.h>.
target_include_directories(c_memorypool PUBLIC "${PROJECT_SOURCE_DIR}/Common/Libraries/Source")

target_link_libraries(c_memorypool PRIVATE rts_config)

if(UNIX)
    # windows.h: GlobalAlloc and the critical sections.
    target_link_libraries(c_memorypool PRIVATE rts_d3d8)
endif()
