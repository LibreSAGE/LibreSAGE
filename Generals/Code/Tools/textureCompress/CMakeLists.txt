# textureCompress, from textureCompress.dsp.
add_executable(g_texturecompress WIN32)
set_target_properties(g_texturecompress PROPERTIES
    OUTPUT_NAME textureCompress
    RUNTIME_OUTPUT_DIRECTORY "${RTS_RUN_DIR}"
)
target_sources(g_texturecompress PRIVATE
    textureCompress.cpp
    textureCompress.rc
)
target_compile_definitions(g_texturecompress PRIVATE _WINDOWS _MBCS)
# The resource compiler ran in the project folder, where the scripts find their files.
target_include_directories(g_texturecompress PRIVATE $<$<COMPILE_LANGUAGE:RC>:${CMAKE_CURRENT_SOURCE_DIR}>)
rts_target_mfc(g_texturecompress SHARED)
target_link_libraries(g_texturecompress PRIVATE rts_config
    user32)
