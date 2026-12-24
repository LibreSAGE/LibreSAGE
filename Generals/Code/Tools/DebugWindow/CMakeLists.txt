# DebugWindow, from DebugWindow.dsp.
add_library(g_debugwindow SHARED)
set_target_properties(g_debugwindow PROPERTIES
    OUTPUT_NAME DebugWindow
    RUNTIME_OUTPUT_DIRECTORY "${RTS_RUN_DIR}"
)
target_sources(g_debugwindow PRIVATE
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
target_compile_definitions(g_debugwindow PRIVATE _WINDOWS _WINDLL _MBCS _USRDLL)
# The resource compiler ran in the project folder, where the scripts find their files.
target_include_directories(g_debugwindow PRIVATE $<$<COMPILE_LANGUAGE:RC>:${CMAKE_CURRENT_SOURCE_DIR}>)
rts_target_mfc(g_debugwindow STATIC)
target_link_libraries(g_debugwindow PRIVATE rts_config)
