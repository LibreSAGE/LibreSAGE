# wdump, the W3D file viewer, from Renegade's wdump.dsp.
add_executable(c_wdump WIN32)
set_target_properties(c_wdump PROPERTIES
    OUTPUT_NAME wdump
    RUNTIME_OUTPUT_DIRECTORY "${RTS_RUN_DIR}"
)
target_sources(c_wdump PRIVATE
    chunk_d.cpp
    FindDialog.cpp
    mainfrm.cpp
    rawfilem.cpp
    stdafx.cpp
    wdeview.cpp
    wdlview.cpp
    wdtview.cpp
    wdump.cpp
    wdump.rc
    wdumpdoc.cpp
    wdview.cpp
    chunk_d.h
    FindDialog.h
    mainfrm.h
    rawfilem.h
    resource.h
    stdafx.h
    wdeview.h
    wdlview.h
    wdtview.h
    wdump.h
    wdumpdoc.h
    wdview.h
)
target_compile_definitions(c_wdump PRIVATE G_CODE_BASE)
# w3d_file.h: the W3D format as the WW3D2 of the games knows it.
# The W3D file format headers of WW3D2, without linking it.
target_include_directories(c_wdump PRIVATE $<TARGET_PROPERTY:c_ww3d2,INTERFACE_INCLUDE_DIRECTORIES>)
# The resource compiler ran in the project folder, where the scripts find their files.
target_include_directories(c_wdump PRIVATE $<$<COMPILE_LANGUAGE:RC>:${CMAKE_CURRENT_SOURCE_DIR}>)
rts_target_mfc(c_wdump SHARED)
target_link_libraries(c_wdump PRIVATE rts_config c_wwstub c_wwlib c_wwmath winmm)
