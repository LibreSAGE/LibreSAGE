# textureCompress, from textureCompress.dsp.
add_executable(c_texturecompress WIN32)
set_target_properties(c_texturecompress PROPERTIES
    OUTPUT_NAME textureCompress
    RUNTIME_OUTPUT_DIRECTORY "${RTS_RUN_DIR}"
)
target_sources(c_texturecompress PRIVATE
    textureCompress.cpp
    textureCompress.rc
)
target_compile_definitions(c_texturecompress PRIVATE _MBCS)
# The resource compiler ran in the project folder, where the scripts find their files.
target_include_directories(c_texturecompress PRIVATE $<$<COMPILE_LANGUAGE:RC>:${CMAKE_CURRENT_SOURCE_DIR}>)
rts_target_mfc(c_texturecompress SHARED)
target_link_libraries(c_texturecompress PRIVATE rts_config
    user32)
