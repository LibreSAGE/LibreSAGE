# Targets for the third-party replacements (see README.md), shared by both games.

# --- zlib 1.1.4 and LZH-Light 1.0 ---------------------------------------------------------
# Compiled into each game's Compression library with that library's settings: the
# *_headers targets give the include layout the game code uses ("ZLib/zlib.h",
# "CompLibHeader/lzhl.h"), the other targets add the sources to whoever links them.
set(include_dir "${CMAKE_CURRENT_BINARY_DIR}/include")
file(COPY "${zlib_1_1_4_SOURCE_DIR}/zlib.h" "${zlib_1_1_4_SOURCE_DIR}/zconf.h"
    DESTINATION "${include_dir}/ZLib")
file(COPY "${lzhl_1_0_SOURCE_DIR}/lzhl.h" DESTINATION "${include_dir}/CompLibHeader")

add_library(zlib_1_1_4_headers INTERFACE)
target_include_directories(zlib_1_1_4_headers INTERFACE "${include_dir}")

add_library(zlib_1_1_4 INTERFACE)
target_sources(zlib_1_1_4 INTERFACE
    ${zlib_1_1_4_SOURCE_DIR}/adler32.c
    ${zlib_1_1_4_SOURCE_DIR}/compress.c
    ${zlib_1_1_4_SOURCE_DIR}/crc32.c
    ${zlib_1_1_4_SOURCE_DIR}/deflate.c
    ${zlib_1_1_4_SOURCE_DIR}/gzio.c
    ${zlib_1_1_4_SOURCE_DIR}/infblock.c
    ${zlib_1_1_4_SOURCE_DIR}/infcodes.c
    ${zlib_1_1_4_SOURCE_DIR}/inffast.c
    ${zlib_1_1_4_SOURCE_DIR}/inflate.c
    ${zlib_1_1_4_SOURCE_DIR}/inftrees.c
    ${zlib_1_1_4_SOURCE_DIR}/infutil.c
    ${zlib_1_1_4_SOURCE_DIR}/maketree.c
    ${zlib_1_1_4_SOURCE_DIR}/trees.c
    ${zlib_1_1_4_SOURCE_DIR}/uncompr.c
    ${zlib_1_1_4_SOURCE_DIR}/zutil.c
)
target_link_libraries(zlib_1_1_4 INTERFACE zlib_1_1_4_headers)

add_library(lzhl_1_0_headers INTERFACE)
target_include_directories(lzhl_1_0_headers INTERFACE "${include_dir}")

add_library(lzhl_1_0 INTERFACE)
target_sources(lzhl_1_0 INTERFACE
    ${lzhl_1_0_SOURCE_DIR}/Huff.cpp
    ${lzhl_1_0_SOURCE_DIR}/Lz.cpp
    ${lzhl_1_0_SOURCE_DIR}/Lzhl.cpp
    ${lzhl_1_0_SOURCE_DIR}/Lzhl_tcp.cpp
)
target_link_libraries(lzhl_1_0 INTERFACE lzhl_1_0_headers)

# --- GameSpy SDK --------------------------------------------------------------------------
# Split into EA's five libraries like gamespy/gen_gamespy_dsp.py does for msdev.
# The game includes the headers as "GameSpy/<module>/<header>.h", the headers include each
# other as "<header>.h"; VC6 needs the SDK's stdint.h.
set(gamespy_src "${gamespysdk_SOURCE_DIR}/src")
set(gamespy_libraries
    gamespy_http GameSpyHTTP "common/darray.c common/gsassert.c common/gsavailable.c common/gscore.c
        common/gscrypt.c common/gsdebug.c common/gslargeint.c common/gsmemory.c
        common/gsplatform.c common/gsplatformsocket.c common/gsplatformthread.c
        common/gsplatformutil.c common/gsrc4.c common/gssha1.c common/gsssl.c
        common/gsstringutil.c common/gsxml.c common/hashtable.c common/md5c.c
        ghttp/ghttpbuffer.c ghttp/ghttpcallbacks.c ghttp/ghttpcommon.c ghttp/ghttpconnection.c
        ghttp/ghttpencryption.c ghttp/ghttpmain.c ghttp/ghttppost.c ghttp/ghttpprocess.c
        ghttp/gssoap.c"
    gamespy_patching GameSpyPatching "pt/ptmain.c"
    gamespy_peer GameSpyPeer "peer/peerautomatch.c peer/peercallbacks.c peer/peerglobalcallbacks.c
        peer/peerhost.c peer/peerkeys.c peer/peermain.c peer/peermangle.c peer/peeroperations.c
        peer/peerping.c peer/peerplayers.c peer/peerqr.c peer/peerrooms.c peer/peersb.c
        chat/chatcallbacks.c chat/chatchannel.c chat/chatcrypt.c chat/chathandlers.c
        chat/chatmain.c chat/chatsocket.c qr2/qr2.c qr2/qr2regkeys.c serverbrowsing/sb_crypt.c
        serverbrowsing/sb_queryengine.c serverbrowsing/sb_server.c
        serverbrowsing/sb_serverbrowsing.c serverbrowsing/sb_serverlist.c natneg/natify.c
        natneg/natneg.c pinger/pingermain.c gt2/gsudpengine.c gt2/gt2auth.c gt2/gt2buffer.c
        gt2/gt2callback.c gt2/gt2connection.c gt2/gt2encode.c gt2/gt2filter.c gt2/gt2main.c
        gt2/gt2message.c gt2/gt2socket.c gt2/gt2utility.c qr/gqueryreporting.c
        gcdkey/gcdkeyc.c gcdkey/gcdkeys.c"
    gamespy_presence GameSpyPresence "gp/gp.c gp/gpi.c gp/gpibuddy.c gp/gpibuffer.c gp/gpicallback.c
        gp/gpiconnect.c gp/gpiinfo.c gp/gpikeys.c gp/gpioperation.c gp/gpipeer.c
        gp/gpiprofile.c gp/gpips3.c gp/gpisearch.c gp/gpitransfer.c gp/gpiunique.c
        gp/gpiutility.c"
    gamespy_stats GameSpyStats "gstats/gbucket.c gstats/gstats.c"
)
while(gamespy_libraries)
    list(POP_FRONT gamespy_libraries library name sources)
    string(REGEX MATCHALL "[^ \t\n]+" sources "${sources}")
    list(TRANSFORM sources PREPEND "${gamespy_src}/")
    add_library(${library} STATIC ${sources})
    target_include_directories(${library} PRIVATE
        "${gamespysdk_SOURCE_DIR}/include/gamespy"
        "${gamespy_src}/stdint"
    )
    target_compile_definitions(${library} PRIVATE _MBCS _LIB GS_PEER _CRT_SECURE_NO_DEPRECATE)
    target_link_libraries(${library} PRIVATE rts_config)
    # As built by msdev (gamespy/gen_gamespy_dsp.py).
    set_target_properties(${library} PROPERTIES
        RTS_NO_AUTO_INLINE ON
        OUTPUT_NAME ${name}
        OUTPUT_NAME_DEBUG ${name}Debug
        OUTPUT_NAME_INTERNAL ${name}Internal
    )
endwhile()

add_library(gamespy INTERFACE)
target_include_directories(gamespy INTERFACE
    "${gamespysdk_SOURCE_DIR}/include"
    "${gamespysdk_SOURCE_DIR}/include/gamespy"
    $<$<BOOL:${IS_VS6_BUILD}>:${gamespy_src}/stdint>
)
target_link_libraries(gamespy INTERFACE
    gamespy_http gamespy_patching gamespy_peer gamespy_presence gamespy_stats
)

# --- Benchmark ----------------------------------------------------------------------------
# Stand-in for EA's BYTEmark Benchmark.lib. msdev merged it into the engine libraries and
# also linked it on its own: "benchmark" for the former, "benchmark_lib" for the latter.
add_library(benchmark OBJECT benchmark/nbench0.c)
target_include_directories(benchmark PUBLIC
    "${PROJECT_SOURCE_DIR}/GeneralsMD/Code/Libraries/Source/Benchmark"
)
target_compile_definitions(benchmark PRIVATE _MBCS _LIB)
set_target_properties(benchmark PROPERTIES RTS_NO_AUTO_INLINE ON RTS_VC6_BLENDED ON)
rts_target_vc6_auto_pch(benchmark)
target_link_libraries(benchmark PRIVATE rts_config)

add_library(benchmark_lib STATIC)
target_link_libraries(benchmark_lib PUBLIC benchmark)
set_target_properties(benchmark_lib PROPERTIES OUTPUT_NAME Benchmark OUTPUT_NAME_DEBUG BenchmarkD)

# --- SafeDisc -----------------------------------------------------------------------------
# CdaPfn.h: the SafeDisc markers expand to nothing.
add_library(rts_safedisc INTERFACE)
target_include_directories(rts_safedisc INTERFACE safedisc)

# --- Tool resources -----------------------------------------------------------------------
# Placeholders for the bitmaps, cursor and sound that the resource scripts of Autorun and
# patchgrabber embed and EA did not release. The resource compiler finds them on the include path.
add_library(rts_tool_resources INTERFACE)
target_include_directories(rts_tool_resources INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/tool-resources")

# --- DbgHelp ------------------------------------------------------------------------------
# StackDump.cpp uses the DbgHelp API. VC6 has neither dbghelp.h nor Dbghelp.lib: the header
# here wraps VC6's imagehlp.h, and the import library is made from imagehlp.lib's exports
# (dbghelp/make-dbghelp-lib.cmake).
add_library(rts_dbghelp INTERFACE)
if(IS_VS6_BUILD)
    target_include_directories(rts_dbghelp INTERFACE dbghelp)

    get_filename_component(vc_dir "${CMAKE_CXX_COMPILER}" DIRECTORY)
    find_program(DUMPBIN dumpbin HINTS "${vc_dir}" REQUIRED)
    find_file(IMAGEHLP_LIB NAMES IMAGEHLP.LIB imagehlp.lib HINTS "${vc_dir}/../Lib" "${VC6_DIR}/VC98/Lib" REQUIRED)

    set(stubs "${CMAKE_CURRENT_BINARY_DIR}/dbghelp_stubs.c")
    set(def "${CMAKE_CURRENT_BINARY_DIR}/dbghelp.def")
    add_custom_command(
        OUTPUT "${stubs}" "${def}"
        COMMAND "${CMAKE_COMMAND}" -DDUMPBIN=${DUMPBIN} -DIMAGEHLP_LIB=${IMAGEHLP_LIB}
                -DSTUBS=${stubs} -DDEF=${def} -P "${CMAKE_CURRENT_SOURCE_DIR}/dbghelp/make-dbghelp-lib.cmake"
        DEPENDS dbghelp/make-dbghelp-lib.cmake
        VERBATIM
    )
    add_library(rts_dbghelp_stubs OBJECT "${stubs}")
    target_compile_options(rts_dbghelp_stubs PRIVATE /Zl)

    set(import_lib "${CMAKE_CURRENT_BINARY_DIR}/Dbghelp.lib")
    add_custom_command(
        OUTPUT "${import_lib}"
        COMMAND "${CMAKE_AR}" /nologo /MACHINE:IX86 "/DEF:${def}" "/OUT:${import_lib}"
                $<TARGET_OBJECTS:rts_dbghelp_stubs>
        DEPENDS rts_dbghelp_stubs "${def}"
        COMMAND_EXPAND_LISTS
        VERBATIM
    )
    add_custom_target(rts_dbghelp_import_lib DEPENDS "${import_lib}")
    add_dependencies(rts_dbghelp rts_dbghelp_import_lib)
    target_link_libraries(rts_dbghelp INTERFACE "${import_lib}")
else()
    target_link_libraries(rts_dbghelp INTERFACE dbghelp)
endif()

# --- NVASM --------------------------------------------------------------------------------
# Stand-in for NVIDIA's shader assembler, run at build time.
if(WIN32)
    add_executable(nvasm nvasm/nvasm.c)
    set_source_files_properties(nvasm/nvasm.c PROPERTIES LANGUAGE CXX)
    target_link_libraries(nvasm PRIVATE d3d8lib gdi32 user32 advapi32)
endif()
