# wdump, the W3D file viewer, from Renegade's wdump.dsp.
add_executable(z_wdump WIN32)
set_target_properties(z_wdump PROPERTIES
    OUTPUT_NAME wdump
    RUNTIME_OUTPUT_DIRECTORY "${RTS_RUN_DIR}"
)
target_sources(z_wdump PRIVATE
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
target_compile_definitions(z_wdump PRIVATE G_CODE_BASE)
# w3d_file.h: the W3D format as Zero Hour's WW3D2 knows it.
target_include_directories(z_wdump PRIVATE ${PROJECT_SOURCE_DIR}/Common/Libraries/Source/WWVegas/WW3D2)
# The resource compiler ran in the project folder, where the scripts find their files.
target_include_directories(z_wdump PRIVATE $<$<COMPILE_LANGUAGE:RC>:${CMAKE_CURRENT_SOURCE_DIR}>)
rts_target_mfc(z_wdump SHARED)
target_link_libraries(z_wdump PRIVATE rts_config c_wwstub c_wwlib c_wwmath winmm)
