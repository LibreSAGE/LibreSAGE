# What the game engine provides to WWLib (operator new and delete, the W3D memory pools, the
# debug log and crash functions), for programs that link the WW libraries without it
# (wdump, W3DView). An object library: the definitions are always linked.
add_library(c_wwstub OBJECT)

target_sources(c_wwstub PRIVATE
    wwstub.cpp
)

target_link_libraries(c_wwstub PRIVATE rts_config c_wwlib)
# DebugCrash shows a message box.
target_link_libraries(c_wwstub INTERFACE $<$<PLATFORM_ID:Windows>:user32>)
