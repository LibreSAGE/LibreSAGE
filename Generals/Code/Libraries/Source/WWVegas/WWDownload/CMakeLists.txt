# FTP patch download (Generals), from WWDownload.dsp.
add_library(g_wwdownload STATIC)

target_sources(g_wwdownload PRIVATE
    Download.cpp
    FTP.CPP
    registry.cpp
    urlBuilder.cpp
    Download.h
    DownloadDebug.h
    downloaddefs.h
    ftp.h
    ftpdefs.h
    Registry.h
    urlBuilder.h
)

target_include_directories(g_wwdownload PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/..
)

target_compile_definitions(g_wwdownload PRIVATE
    _MBCS
    _LIB
    $<$<CONFIG:Internal>:DEBUG>
)

target_link_libraries(g_wwdownload
    PRIVATE
        rts_config
)

# The library names of the original project.
set_target_properties(g_wwdownload PROPERTIES
    OUTPUT_NAME WWDownload
    OUTPUT_NAME_DEBUG WWDownloadDebug
    OUTPUT_NAME_INTERNAL WWDownloadInternal
)

# VC6 code generation as in the original project (automatic precompiled headers).
rts_target_vc6_auto_pch(g_wwdownload)

# VC6 code generation as in the original project (browse information).
rts_target_vc6_browse_info(g_wwdownload)
