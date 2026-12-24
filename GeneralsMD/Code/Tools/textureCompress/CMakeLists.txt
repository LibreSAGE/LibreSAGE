# textureCompress, from textureCompress.dsp.
add_executable(z_texturecompress WIN32)
set_target_properties(z_texturecompress PROPERTIES
    OUTPUT_NAME textureCompress
    RUNTIME_OUTPUT_DIRECTORY "${RTS_RUN_DIR}"
)
target_sources(z_texturecompress PRIVATE
    textureCompress.cpp
    textureCompress.rc
)
target_compile_definitions(z_texturecompress PRIVATE _WINDOWS _MBCS)
# The resource compiler ran in the project folder, where the scripts find their files.
target_include_directories(z_texturecompress PRIVATE $<$<COMPILE_LANGUAGE:RC>:${CMAKE_CURRENT_SOURCE_DIR}>)
rts_target_mfc(z_texturecompress SHARED)
target_link_libraries(z_texturecompress PRIVATE rts_config
    user32)
