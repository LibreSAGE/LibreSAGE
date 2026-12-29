# Compiler detection and toolchain-wide settings. Included after config.cmake: the
# code generation options are added to the rts_config target.

message(STATUS "C++ compiler: ${CMAKE_CXX_COMPILER_ID} ${CMAKE_CXX_COMPILER_VERSION}")

# Visual C++ 6.0, the compiler the game shipped with.
if(MSVC AND MSVC_VERSION LESS 1300)
    set(IS_VS6_BUILD TRUE)
else()
    set(IS_VS6_BUILD FALSE)
endif()

# Code generation. A few original projects differ from the defaults; they say so with
# these target properties:
#   RTS_NO_EXCEPTIONS   built without C++ exception handling
#   RTS_NO_AUTO_INLINE  Release inlines only functions declared inline (/Ob1, not /Ob2)
#   RTS_VC6_BLENDED     VC6: no Pentium Pro tuning (/G6) and the single-threaded C runtime
if(MSVC)
    set(no_exceptions "$<BOOL:$<TARGET_PROPERTY:RTS_NO_EXCEPTIONS>>")
    set(no_auto_inline "$<BOOL:$<TARGET_PROPERTY:RTS_NO_AUTO_INLINE>>")
    set(blended "$<BOOL:$<TARGET_PROPERTY:RTS_VC6_BLENDED>>")
    if(IS_VS6_BUILD)
        set(exceptions_flag /GX)
    else()
        set(exceptions_flag /EHsc)
    endif()
    target_compile_options(rts_config INTERFACE
        $<$<NOT:${no_exceptions}>:${exceptions_flag}>
        $<$<AND:$<CONFIG:Release>,$<NOT:${no_auto_inline}>>:/Ob2>
        $<$<AND:$<BOOL:${IS_VS6_BUILD}>,$<NOT:${blended}>>:/G6>
    )
    unset(no_exceptions)
    unset(no_auto_inline)
    unset(blended)
    unset(exceptions_flag)
endif()

# GCC and Clang optimize on the assumption that the code avoids what the C++ standard leaves
# undefined. Visual C++ does not, and the game relies on it: values read through pointers of
# another type, integers that overflow, member functions called on NULL. FP contraction
# (fused multiply-add) would change the results of the simulation from one CPU to another.
if(NOT MSVC)
    target_compile_options(rts_config INTERFACE
        -fno-strict-aliasing
        -fwrapv
        -fno-delete-null-pointer-checks
        -ffp-contract=off)
    # The sources have no C++20 modules, so CMake need not look for them.
    set(CMAKE_CXX_SCAN_FOR_MODULES OFF)
endif()

# Sanitizers.
if(RTS_ASAN OR RTS_UBSAN)
    if(MSVC)
        message(FATAL_ERROR "RTS_ASAN and RTS_UBSAN need GCC or Clang.")
    endif()
    # Line numbers and complete call stacks in the reports.
    target_compile_options(rts_config INTERFACE -g -fno-omit-frame-pointer)
endif()
if(RTS_ASAN)
    # ASAN_OPTIONS=halt_on_error=0 goes on after an error.
    target_compile_options(rts_config INTERFACE -fsanitize=address -fsanitize-recover=address)
    target_link_options(rts_config INTERFACE -fsanitize=address)
    # GameMemory.cpp: no pools, which would hide the errors, nor their own debug information.
    target_compile_definitions(rts_config INTERFACE RTS_ASAN DISABLE_MEMORYPOOL_DEBUG)
endif()
if(RTS_UBSAN)
    # Without the checks for NULL and of the vtable, which reads it from NULL, too: the game calls
    # member functions on NULL (see above).
    target_compile_options(rts_config INTERFACE -fsanitize=undefined -fno-sanitize=null,vptr)
    target_link_options(rts_config INTERFACE -fsanitize=undefined)
endif()

# Code coverage: each object counts how often its lines run, for gcov.
if(RTS_COVERAGE)
    if(MSVC)
        message(FATAL_ERROR "RTS_COVERAGE needs GCC or Clang.")
    endif()
    # Not optimized, so that each line keeps its own counter, and atomic counters, as the engine
    # has threads.
    target_compile_options(rts_config INTERFACE --coverage -O0 -fprofile-update=atomic)
    target_link_options(rts_config INTERFACE --coverage)
endif()

# Language standard of the modern compilers (VC6 knows only its own dialect).
# MSVC gets the switch directly instead of through cxx_std_20, as /permissive has to come
# after it (CMake adds the standard switch last):
#   /Zc:char8_t-   u8"..." literals stay arrays of char, as before C++20
#   /permissive    the C++20 switch implies strict conformance (/permissive-), which much
#                  of the old code does not meet yet
if(MSVC AND NOT IS_VS6_BUILD)
    target_compile_options(rts_config INTERFACE
        $<$<COMPILE_LANGUAGE:CXX>:/std:c++20 /Zc:char8_t- /permissive>)
elseif(NOT IS_VS6_BUILD)
    target_compile_features(rts_config INTERFACE cxx_std_20)
endif()

# The C runtime DLL (/MD, /MDd), as in the original projects.
# RTS_VC6_BLENDED targets get no runtime flag with VC6, which is its single-threaded /ML.
# The modern compilers have no single-threaded runtime, and no flag would mean the release
# runtime /MT even in Debug, against the _DEBUG headers; those targets (libraries linked
# into the game among them) get the runtime DLL as well.
if(IS_VS6_BUILD)
    set(CMAKE_MSVC_RUNTIME_LIBRARY
        "$<$<NOT:$<BOOL:$<TARGET_PROPERTY:RTS_VC6_BLENDED>>>:MultiThreaded$<$<CONFIG:Debug>:Debug>DLL>")
    # In Debug, the debug one (/MLd): the _DEBUG headers need the debug C runtime.
    target_compile_options(rts_config INTERFACE
        $<$<AND:$<CONFIG:Debug>,$<BOOL:$<TARGET_PROPERTY:RTS_VC6_BLENDED>>>:/MLd>)
else()
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL")
endif()

# Debug information for every configuration; it does not change the generated code.
# VC6, as in the original projects:
# - Debug and Internal: one PDB per target (/Zi), which the executable's PDB refers to.
#   VC6 cannot write one PDB from parallel compiles, so the compiles of a target run one
#   at a time (see rts_vc6_configure_targets).
# - Release: only the executables' own code has debug information. It goes into the
#   objects (/Z7), so the compiles can run in parallel; VC6's linker runs out of memory
#   with the debug information of all libraries.
if(IS_VS6_BUILD)
    set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT
        "$<IF:$<CONFIG:Release>,$<$<STREQUAL:$<TARGET_PROPERTY:TYPE>,EXECUTABLE>:Embedded>,ProgramDatabase>")
else()
    # Current Visual C++: in the objects (/Z7). With one PDB per library (/Zi), all parallel
    # compiles wait for the one process that writes it, and the links take longer. The
    # executables still get their PDB.
    set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "Embedded")
endif()

if(IS_VS6_BUILD)
    # Ninja finds the headers of a .rc file with cl /showIncludes, which VC6 does not know:
    # its warning would end up in the dependencies, and every build would redo the
    # resources and relink. VC6 builds skip the scan.
    set(CMAKE_NINJA_CMCLDEPS_RC OFF)

    # VC6 cannot list the headers of a compile (no /showIncludes), so Ninja would not
    # rebuild anything when a header changes. vc6deps.exe runs each compile and writes the
    # headers to the depfile Ninja reads (see cmake/vc6deps.c). It is built with VC6 here.
    set(vc6deps_src "${CMAKE_CURRENT_LIST_DIR}/vc6deps.c")
    set(vc6deps_exe "${CMAKE_BINARY_DIR}/vc6deps.exe")
    set_property(DIRECTORY "${CMAKE_SOURCE_DIR}" APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${vc6deps_src}")
    if(NOT EXISTS "${vc6deps_exe}" OR "${vc6deps_src}" IS_NEWER_THAN "${vc6deps_exe}")
        file(MAKE_DIRECTORY "${CMAKE_BINARY_DIR}/CMakeFiles/vc6deps")
        execute_process(
            COMMAND "${CMAKE_C_COMPILER}" /nologo /O1 /W3 "${vc6deps_src}" "/Fe${vc6deps_exe}"
            WORKING_DIRECTORY "${CMAKE_BINARY_DIR}/CMakeFiles/vc6deps"
            RESULT_VARIABLE result
            OUTPUT_VARIABLE output
            ERROR_VARIABLE output)
        if(NOT result EQUAL 0)
            message(FATAL_ERROR "Building vc6deps.exe failed:\n${output}")
        endif()
    endif()
    if(CMAKE_HOST_WIN32)
        set(CMAKE_C_COMPILER_LAUNCHER "${vc6deps_exe}")
        set(CMAKE_CXX_COMPILER_LAUNCHER "${vc6deps_exe}")
    else()
        # From Linux, the compiler is a script that runs VC6 under Wine (docker/vc6/bin/cl),
        # which vc6deps.exe cannot start. The script runs the compile through vc6deps.exe
        # when VC6DEPS names it.
        set(CMAKE_C_COMPILER_LAUNCHER env "VC6DEPS=${vc6deps_exe}")
        set(CMAKE_CXX_COMPILER_LAUNCHER env "VC6DEPS=${vc6deps_exe}")
    endif()
    unset(vc6deps_src)
    unset(vc6deps_exe)

    # VC6's link.exe does not cope with parallel links (under Wine).
    set_property(GLOBAL APPEND PROPERTY JOB_POOLS link=1)
    set(CMAKE_JOB_POOL_LINK link)
endif()

# VC6's automatic precompiled headers (/YX) change the generated code, so VC6 builds use
# them where the original project did. Every source gets its own PCH file: no clashes
# between parallel compiles, and the same result whatever the build order. Covers the
# sources of <target> and the interface sources of the targets it links.
function(rts_target_vc6_auto_pch target)
    if(NOT IS_VS6_BUILD)
        return()
    endif()
    get_target_property(sources ${target} SOURCES)
    get_target_property(links ${target} LINK_LIBRARIES)
    foreach(link IN LISTS links)
        if(TARGET ${link})
            get_target_property(interface_sources ${link} INTERFACE_SOURCES)
            if(interface_sources)
                list(APPEND sources ${interface_sources})
            endif()
        endif()
    endforeach()
    get_target_property(binary_dir ${target} BINARY_DIR)
    # VC6 does not create the directory of a /Fp file itself.
    file(MAKE_DIRECTORY "${binary_dir}/CMakeFiles/${target}.dir/autopch")
    foreach(file IN LISTS sources)
        if(file MATCHES "\\.(c|cpp|cxx)$")
            get_filename_component(name "${file}" NAME)
            string(MD5 id "${file}")
            string(SUBSTRING "${id}" 0 8 id)
            set(pch "${binary_dir}/CMakeFiles/${target}.dir/autopch/${name}-${id}.pch")
            set_property(SOURCE "${file}" TARGET_DIRECTORY ${target} APPEND PROPERTY
                COMPILE_OPTIONS /YX "/Fp${pch}")
        endif()
    endforeach()
endfunction()

# Libraries that a tool's project named in its link command. msdev passed them by file name
# first, then the outputs of the projects it depends on by path. The linker searches a
# library once per spelling, and the second search matters: WWLib's _purecall must come
# before the C runtime's (see also Main/CMakeLists.txt).
function(rts_target_link_by_name target)
    foreach(library IN LISTS ARGN)
        target_link_libraries(${target} PRIVATE $<TARGET_LINKER_FILE_NAME:${library}>)
        target_link_directories(${target} PRIVATE $<TARGET_LINKER_FILE_DIR:${library}>)
        add_dependencies(${target} ${library})
    endforeach()
endfunction()

# Folders with the MFC DLLs of the toolset, copied next to the tools that use MFC as a
# DLL, so they run without an installed redistributable (and under Wine, which has none).
# Default: the redistributable folders of the Visual Studio environment (VCToolsRedistDir,
# set by vcvars). The Docker builds pass theirs.
if(NOT DEFINED RTS_MFC_RUNTIME_DIRS AND DEFINED ENV{VCToolsRedistDir})
    file(TO_CMAKE_PATH "$ENV{VCToolsRedistDir}" redist)
    file(GLOB mfc_dirs "${redist}/x86/Microsoft.VC*.MFC" "${redist}/debug_nonredist/x86/Microsoft.VC*.DebugMFC")
    set(RTS_MFC_RUNTIME_DIRS "${mfc_dirs}")
endif()
set(RTS_MFC_RUNTIME_DIRS "${RTS_MFC_RUNTIME_DIRS}" CACHE STRING "Folders with the MFC DLLs to put next to the tools")

# MFC for a tool, as its project used it: SHARED (MFC DLL, _AFXDLL) or STATIC (MFC
# linked in). The headers select the MFC libraries themselves (#pragma comment(lib)). The
# static MFC libraries require the static C runtime.
function(rts_target_mfc target kind)
    if(kind STREQUAL "SHARED")
        target_compile_definitions(${target} PRIVATE _AFXDLL)
        set_property(TARGET ${target} PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL")
        # The MFC DLL (ANSI) of the configuration, if one of RTS_MFC_RUNTIME_DIRS has it.
        if(IS_VS6_BUILD)
            set(dll mfc42)
        else()
            set(dll mfc140)
        endif()
        if(CMAKE_BUILD_TYPE STREQUAL "Debug")
            string(APPEND dll d)
        endif()
        # One copy per run folder (RTS_RUN_DIR, where all tools go), which the tools depend on.
        find_file(mfc_dll ${dll}.dll PATHS ${RTS_MFC_RUNTIME_DIRS} NO_DEFAULT_PATH NO_CACHE)
        if(mfc_dll)
            string(MAKE_C_IDENTIFIER "rts_mfc_runtime_${RTS_RUN_DIR}" copy_target)
            if(NOT TARGET ${copy_target})
                add_custom_command(OUTPUT "${RTS_RUN_DIR}/${dll}.dll"
                    COMMAND ${CMAKE_COMMAND} -E make_directory "${RTS_RUN_DIR}"
                    COMMAND ${CMAKE_COMMAND} -E copy_if_different "${mfc_dll}" "${RTS_RUN_DIR}/${dll}.dll"
                    DEPENDS "${mfc_dll}"
                    VERBATIM)
                add_custom_target(${copy_target} DEPENDS "${RTS_RUN_DIR}/${dll}.dll")
            endif()
            add_dependencies(${target} ${copy_target})
        endif()
    elseif(kind STREQUAL "STATIC")
        set_property(TARGET ${target} PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
    else()
        message(FATAL_ERROR "rts_target_mfc: kind must be SHARED or STATIC, not '${kind}'")
    endif()
endfunction()

# VC6 code generation of a project that wrote browse information (/Fr): it changes how VC6
# numbers its internal symbols, and so the order of some instructions. The .sbr files are
# not used.
function(rts_target_vc6_browse_info target)
    if(NOT IS_VS6_BUILD)
        return()
    endif()
    get_target_property(binary_dir ${target} BINARY_DIR)
    set(dir "${binary_dir}/CMakeFiles/${target}.dir/sbr")
    file(MAKE_DIRECTORY "${dir}")
    target_compile_options(${target} PRIVATE "/Fr${dir}/")
endfunction()

# VC6 Debug and Internal builds: the compiles of each target share its PDB, which VC6 can
# only write from one compile at a time, so each target gets a job pool of one. Targets
# still build in parallel. Runs at the end of the top-level CMakeLists.txt, once all
# targets exist, and for each folder that both games add (rts_add_game_tools): CMake finds
# only one of the two by the source folder, so those are passed as build folders.
function(rts_vc6_configure_targets dir)
    if(NOT IS_VS6_BUILD OR CMAKE_BUILD_TYPE STREQUAL "Release")
        return()
    endif()
    get_property(targets DIRECTORY "${dir}" PROPERTY BUILDSYSTEM_TARGETS)
    foreach(target IN LISTS targets)
        get_target_property(type ${target} TYPE)
        get_target_property(pool ${target} JOB_POOL_COMPILE)
        if(NOT pool AND type MATCHES "^(STATIC_LIBRARY|OBJECT_LIBRARY|SHARED_LIBRARY|MODULE_LIBRARY|EXECUTABLE)$")
            set_property(GLOBAL APPEND PROPERTY JOB_POOLS compile_${target}=1)
            set_property(TARGET ${target} PROPERTY JOB_POOL_COMPILE compile_${target})
        endif()
    endforeach()
    get_property(subdirs DIRECTORY "${dir}" PROPERTY SUBDIRECTORIES)
    foreach(subdir IN LISTS subdirs)
        rts_vc6_configure_targets("${subdir}")
    endforeach()
endfunction()

cmake_language(DEFER DIRECTORY "${CMAKE_SOURCE_DIR}"
    CALL rts_vc6_configure_targets "${CMAKE_SOURCE_DIR}")
