# mangler, from mangler.dsp.
add_executable(z_mangler)
set_target_properties(z_mangler PROPERTIES
    OUTPUT_NAME mangler
    RUNTIME_OUTPUT_DIRECTORY "${RTS_RUN_DIR}"
)
target_sources(z_mangler PRIVATE
    wlib/configfile.cpp
    wlib/critsec.cpp
    wlib/monod.cpp
    wlib/sem4.cpp
    wlib/streamer.cpp
    wlib/syslogd.cpp
    wlib/threadfac.cpp
    wlib/timezone.cpp
    wlib/wdebug.cpp
    wlib/wstring.cpp
    wlib/wtime.cpp
    wlib/xtime.cpp
    wnet/field.cpp
    wnet/packet.cpp
    wnet/tcp.cpp
    wnet/udp.cpp
    crc.cpp
    mangler.cpp
    wlib/arraylist.h
    wlib/configfile.h
    wlib/critsec.h
    wlib/dictionary.h
    wlib/filed.h
    wlib/linkedlist.h
    wlib/mboxd.h
    wlib/monod.h
    wlib/odevice.h
    wlib/sem4.h
    wlib/stderrd.h
    wlib/stdoutd.h
    wlib/streamer.h
    wlib/syslogd.h
    wlib/threadfac.h
    wlib/threadsafe.h
    wlib/timezone.h
    wlib/ustring.h
    wlib/wdebug.h
    wlib/wstring.h
    wlib/wstypes.h
    wlib/wtime.h
    wlib/xtime.h
    wnet/field.h
    wnet/packet.h
    wnet/tcp.h
    wnet/udp.h
    crc.h
    endian.h
    mangler.h
)
target_compile_definitions(z_mangler PRIVATE _CONSOLE _MBCS)
target_include_directories(z_mangler PRIVATE
    wlib
    wnet
)
# The project used the single-threaded C runtime (/ML).
set_target_properties(z_mangler PROPERTIES RTS_VC6_BLENDED ON)
target_link_libraries(z_mangler PRIVATE rts_config)
if(WIN32)
    target_link_libraries(z_mangler PRIVATE
        kernel32 user32 gdi32 winspool comdlg32 advapi32 shell32 ole32 oleaut32 uuid odbc32 odbccp32 wsock32)
else()
    find_package(Threads REQUIRED)
    target_link_libraries(z_mangler PRIVATE Threads::Threads)
endif()

# manglertest, from manglertest.dsp.
add_executable(z_manglertest)
set_target_properties(z_manglertest PROPERTIES
    OUTPUT_NAME manglertest
    RUNTIME_OUTPUT_DIRECTORY "${RTS_RUN_DIR}"
)
target_sources(z_manglertest PRIVATE
    wnet/field.cpp
    wnet/packet.cpp
    wnet/tcp.cpp
    wnet/udp.cpp
    wlib/configfile.cpp
    wlib/critsec.cpp
    wlib/monod.cpp
    wlib/sem4.cpp
    wlib/streamer.cpp
    wlib/syslogd.cpp
    wlib/threadfac.cpp
    wlib/timezone.cpp
    wlib/wdebug.cpp
    wlib/wstring.cpp
    wlib/wtime.cpp
    wlib/xtime.cpp
    crc.cpp
    manglertest.cpp
    wnet/field.h
    wnet/packet.h
    wnet/tcp.h
    wnet/udp.h
    wlib/arraylist.h
    wlib/configfile.h
    wlib/critsec.h
    wlib/dictionary.h
    wlib/filed.h
    wlib/linkedlist.h
    wlib/mboxd.h
    wlib/monod.h
    wlib/odevice.h
    wlib/sem4.h
    wlib/stderrd.h
    wlib/stdoutd.h
    wlib/streamer.h
    wlib/syslogd.h
    wlib/threadfac.h
    wlib/threadsafe.h
    wlib/timezone.h
    wlib/ustring.h
    wlib/wdebug.h
    wlib/wstring.h
    wlib/wstypes.h
    wlib/wtime.h
    wlib/xtime.h
    crc.h
    endian.h
)
target_compile_definitions(z_manglertest PRIVATE _CONSOLE _MBCS)
target_include_directories(z_manglertest PRIVATE
    wlib
    wnet
)
# The project used the single-threaded C runtime (/ML).
set_target_properties(z_manglertest PROPERTIES RTS_VC6_BLENDED ON)
target_link_libraries(z_manglertest PRIVATE rts_config)
if(WIN32)
    target_link_libraries(z_manglertest PRIVATE
        kernel32 user32 gdi32 winspool comdlg32 advapi32 shell32 ole32 oleaut32 uuid odbc32 odbccp32 wsock32)
else()
    find_package(Threads REQUIRED)
    target_link_libraries(z_manglertest PRIVATE Threads::Threads)
endif()
