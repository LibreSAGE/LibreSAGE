# DebugWindow, from DebugWindow.dsp.
add_library(c_debugwindow SHARED)
set_target_properties(c_debugwindow PROPERTIES
    OUTPUT_NAME DebugWindow
    RUNTIME_OUTPUT_DIRECTORY "${RTS_RUN_DIR}"
)
target_sources(c_debugwindow PRIVATE
    DebugWindow.cpp
    DebugWindow.def
    DebugWindow.rc
    DebugWindowDialog.cpp
    StdAfx.cpp
    DebugWindow.h
    DebugWindowDialog.h
    DebugWindowExport.h
    Resource.h
    StdAfx.h
)
target_compile_definitions(c_debugwindow PRIVATE _WINDLL _MBCS _USRDLL)
# The resource compiler ran in the project folder, where the scripts find their files.
target_include_directories(c_debugwindow PRIVATE $<$<COMPILE_LANGUAGE:RC>:${CMAKE_CURRENT_SOURCE_DIR}>)
rts_target_mfc(c_debugwindow STATIC)
target_link_libraries(c_debugwindow PRIVATE rts_config)
