# Compatibility headers: replacements for the x86 inline assembly and for compiler
# intrinsics that not every compiler has. Every target gets them through rts_config.
add_library(rts_compat INTERFACE)
target_include_directories(rts_compat INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(rts_config INTERFACE rts_compat)
