# Initial compiler and linker flags, read by project() through CMAKE_USER_MAKE_RULES_OVERRIDE
# (before the flag cache variables exist). Replaces CMake's own defaults, which add
# options the original projects never used (RTTI, /D_WINDOWS, ...). Code generation
# options that some targets turn off are added by cmake/compilers.cmake instead.

if(CMAKE_C_COMPILER_ID STREQUAL "MSVC" OR CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
    if(MSVC_VERSION LESS 1300)
        set(_rts_rtc "/GZ")     # VC6 spelling of /RTC1
    else()
        set(_rts_rtc "/RTC1")
    endif()

    foreach(_lang C CXX)
        set(CMAKE_${_lang}_FLAGS_INIT "/W3")
        set(CMAKE_${_lang}_FLAGS_RELEASE_INIT "/O2")
        set(CMAKE_${_lang}_FLAGS_DEBUG_INIT "/Od ${_rts_rtc}")
        # The libraries are named explicitly, in the order of the original link commands.
        set(CMAKE_${_lang}_STANDARD_LIBRARIES_INIT "")
    endforeach()

    # Always write a PDB (Release included), never link incrementally.
    foreach(_kind EXE SHARED MODULE)
        set(CMAKE_${_kind}_LINKER_FLAGS_INIT "/machine:I386 /DEBUG /INCREMENTAL:NO")
        set(CMAKE_${_kind}_LINKER_FLAGS_RELEASE_INIT "/OPT:REF /OPT:ICF")
        set(CMAKE_${_kind}_LINKER_FLAGS_DEBUG_INIT "")
    endforeach()

    unset(_rts_rtc)
endif()
