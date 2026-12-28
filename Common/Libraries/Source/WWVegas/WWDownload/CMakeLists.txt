# FTP patch download of both games, from WWDownload.dsp. The programs that link it define the
# game's registry key and SKU (WWDownloadRegistryKey, WWDownloadSKU).
add_library(c_wwdownload STATIC)

target_sources(c_wwdownload PRIVATE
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

target_include_directories(c_wwdownload PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/..
)

target_compile_definitions(c_wwdownload PRIVATE
    _MBCS
    _LIB
    $<$<CONFIG:Internal>:DEBUG>
)

target_link_libraries(c_wwdownload
    PRIVATE
        rts_config
        # The sockets and Win32 functions from Common/Compat.
        $<$<BOOL:${UNIX}>:rts_d3d8>
)

# The library names of the original project.
set_target_properties(c_wwdownload PROPERTIES
    OUTPUT_NAME WWDownload
    OUTPUT_NAME_DEBUG WWDownloadDebug
    OUTPUT_NAME_INTERNAL WWDownloadInternal
)

# VC6 code generation as in the original project (automatic precompiled headers).
rts_target_vc6_auto_pch(c_wwdownload)

# VC6 code generation as in the original project (browse information).
rts_target_vc6_browse_info(c_wwdownload)
