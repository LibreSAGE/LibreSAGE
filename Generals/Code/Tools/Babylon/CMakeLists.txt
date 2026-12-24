# noxstring, from noxstring.dsp.
add_executable(g_noxstring WIN32)
set_target_properties(g_noxstring PROPERTIES
    OUTPUT_NAME babylon
    RUNTIME_OUTPUT_DIRECTORY "${RTS_RUN_DIR}"
)
target_sources(g_noxstring PRIVATE
    bin.cpp
    DlgProxy.cpp
    excel8.cpp
    expimp.cpp
    ExportDlg.cpp
    fileops.cpp
    GenerateDlg.cpp
    iff.cpp
    list.cpp
    loadsave.cpp
    MatchDlg.cpp
    noxstring.cpp
    noxstring.rc
    noxstringDlg.cpp
    olestring.cpp
    ProceedDlg.cpp
    Report.cpp
    RetranslateDlg.cpp
    StdAfx.cpp
    transcs.cpp
    TransDB.cpp
    VerifyDlg.cpp
    VerifyTextDlg.cpp
    ViewDBsDlg.cpp
    XLStuff.cpp
    bin.h
    DlgProxy.h
    excel8.h
    expimp.h
    ExportDlg.h
    fileops.h
    GenerateDlg.h
    iff.h
    list.h
    loadsave.h
    MatchDlg.h
    noxstring.h
    noxstringDlg.h
    olestring.h
    ProceedDlg.h
    Report.h
    resource.h
    RetranslateDlg.h
    StdAfx.h
    transcs.h
    TransDB.h
    VerifyDlg.h
    VerifyTextDlg.h
    VIEWDBSII.h
    XLStuff.h
)
target_compile_definitions(g_noxstring PRIVATE _WINDOWS _MBCS)
# The resource compiler ran in the project folder, where the scripts find their files.
target_include_directories(g_noxstring PRIVATE $<$<COMPILE_LANGUAGE:RC>:${CMAKE_CURRENT_SOURCE_DIR}>)
rts_target_mfc(g_noxstring SHARED)
target_link_libraries(g_noxstring PRIVATE rts_config)
