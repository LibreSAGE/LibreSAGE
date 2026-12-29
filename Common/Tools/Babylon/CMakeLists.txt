# Babylon, from Babylon.dsp.
add_executable(c_babylon WIN32)
set_target_properties(c_babylon PROPERTIES
    OUTPUT_NAME babylon
    RUNTIME_OUTPUT_DIRECTORY "${RTS_RUN_DIR}"
)
target_sources(c_babylon PRIVATE
    Babylon.cpp
    Babylon.rc
    BabylonDlg.cpp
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
    Babylon.h
    BabylonDlg.h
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
target_compile_definitions(c_babylon PRIVATE _MBCS)
# The resource compiler ran in the project folder, where the scripts find their files.
target_include_directories(c_babylon PRIVATE $<$<COMPILE_LANGUAGE:RC>:${CMAKE_CURRENT_SOURCE_DIR}>)
rts_target_mfc(c_babylon SHARED)
target_link_libraries(c_babylon PRIVATE rts_config)
