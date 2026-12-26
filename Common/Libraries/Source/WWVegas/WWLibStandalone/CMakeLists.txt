# What the game engine provides to WWLib (operator new and delete, the W3D memory pools, the
# debug log and crash functions), for programs that link the WW libraries without it
# (wdump, W3DView). An object library: the definitions are always linked.
add_library(c_wwlibstandalone OBJECT)

target_sources(c_wwlibstandalone PRIVATE
    wwlibstandalone.cpp
)

target_link_libraries(c_wwlibstandalone PRIVATE rts_config c_wwlib)
