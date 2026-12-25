# matchbot: the GameSpy QuickMatch server, a Unix console program (it had no project
# file in the source release). It shares the wlib and wnet libraries of mangler.
add_executable(z_matchbot)
set_target_properties(z_matchbot PROPERTIES
    OUTPUT_NAME matchbot
    RUNTIME_OUTPUT_DIRECTORY "${RTS_RUN_DIR}"
)
target_sources(z_matchbot PRIVATE
    debug.cpp
    encrypt.cpp
    generals.cpp
    global.cpp
    main.cpp
    matcher.cpp
    mydebug.cpp
    rand.cpp
    ../mangler/wlib/configfile.cpp
    ../mangler/wlib/critsec.cpp
    ../mangler/wlib/monod.cpp
    ../mangler/wlib/sem4.cpp
    ../mangler/wlib/streamer.cpp
    ../mangler/wlib/syslogd.cpp
    ../mangler/wlib/threadfac.cpp
    ../mangler/wlib/timezone.cpp
    ../mangler/wlib/wdebug.cpp
    ../mangler/wlib/wstring.cpp
    ../mangler/wlib/wtime.cpp
    ../mangler/wlib/xtime.cpp
    ../mangler/wnet/field.cpp
    ../mangler/wnet/packet.cpp
    ../mangler/wnet/tcp.cpp
    ../mangler/wnet/udp.cpp
    debug.h
    encrypt.h
    generals.h
    global.h
    matcher.h
    mydebug.h
    rand.h
    ../mangler/wlib/arraylist.h
    ../mangler/wlib/configfile.h
    ../mangler/wlib/critsec.h
    ../mangler/wlib/dictionary.h
    ../mangler/wlib/filed.h
    ../mangler/wlib/linkedlist.h
    ../mangler/wlib/mboxd.h
    ../mangler/wlib/monod.h
    ../mangler/wlib/odevice.h
    ../mangler/wlib/sem4.h
    ../mangler/wlib/stderrd.h
    ../mangler/wlib/stdoutd.h
    ../mangler/wlib/streamer.h
    ../mangler/wlib/syslogd.h
    ../mangler/wlib/threadfac.h
    ../mangler/wlib/threadsafe.h
    ../mangler/wlib/timezone.h
    ../mangler/wlib/ustring.h
    ../mangler/wlib/wdebug.h
    ../mangler/wlib/wstring.h
    ../mangler/wlib/wstypes.h
    ../mangler/wlib/wtime.h
    ../mangler/wlib/xtime.h
    ../mangler/wnet/field.h
    ../mangler/wnet/packet.h
    ../mangler/wnet/tcp.h
    ../mangler/wnet/udp.h
)
target_compile_definitions(z_matchbot PRIVATE _CONSOLE)
target_include_directories(z_matchbot PRIVATE
    ../mangler/wlib
    ../mangler/wnet
)
target_link_libraries(z_matchbot PRIVATE rts_config gamespy-sdk::gamespy)
if(WIN32)
    target_link_libraries(z_matchbot PRIVATE wsock32 advapi32 user32)
else()
    find_package(Threads REQUIRED)
    target_link_libraries(z_matchbot PRIVATE Threads::Threads)
endif()
