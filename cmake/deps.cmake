# Third-party replacements (see deps/README.md), pinned in deps/pins.txt.
#
# Each pin becomes a FetchContent dependency named after it with "-" and "." replaced by
# "_" (min-dx8-sdk -> min_dx8_sdk). Point FETCHCONTENT_SOURCE_DIR_<NAME> (upper case) at an
# existing checkout to build without downloading, as docker/vc6 does.

include(FetchContent)

file(STRINGS "${PROJECT_SOURCE_DIR}/deps/pins.txt" _rts_pins REGEX "^[^#]")
foreach(_pin IN LISTS _rts_pins)
    string(REGEX MATCHALL "[^ \t]+" _fields "${_pin}")
    list(GET _fields 0 _name)
    list(GET _fields 1 _repository)
    list(GET _fields 2 _commit)
    string(REGEX REPLACE "[-.]" "_" _name "${_name}")
    # Only some of the repositories are CMake projects that fit this build; the others
    # are just sources, so never add_subdirectory() them by default (SOURCE_SUBDIR).
    FetchContent_Declare(${_name}
        GIT_REPOSITORY "${_repository}"
        GIT_TAG "${_commit}"
        SOURCE_SUBDIR "-"
    )
endforeach()

# Sources only: compiled by the targets in deps/ and the games' Compression libraries.
FetchContent_MakeAvailable(zlib_1_1_4 lzhl_1_0 GamespySDK)

if(WIN32 AND CMAKE_SIZEOF_VOID_P EQUAL 4)
    FetchContent_MakeAvailable(min_dx8_sdk stlport_4_5_3 miles_sdk_stub bink_sdk_stub)
    # These are CMake projects: add them after all.
    add_subdirectory("${min_dx8_sdk_SOURCE_DIR}" "${min_dx8_sdk_BINARY_DIR}" EXCLUDE_FROM_ALL SYSTEM)
    add_subdirectory("${stlport_4_5_3_SOURCE_DIR}" "${stlport_4_5_3_BINARY_DIR}" EXCLUDE_FROM_ALL SYSTEM)
    add_subdirectory("${miles_sdk_stub_SOURCE_DIR}" "${miles_sdk_stub_BINARY_DIR}" EXCLUDE_FROM_ALL SYSTEM)
    add_subdirectory("${bink_sdk_stub_SOURCE_DIR}" "${bink_sdk_stub_BINARY_DIR}" EXCLUDE_FROM_ALL SYSTEM)
endif()

# VC6: EA's global include path started with the patched STLport 4.5.3 (instead of VC6's
# own C++ library) and the DirectX 8 SDK, whose headers (ddraw.h, dinput.h, ...) are newer
# than VC6's. Every project compiled against them.
if(IS_VS6_BUILD)
    target_link_libraries(rts_config INTERFACE stlport)
    target_include_directories(rts_config INTERFACE
        $<TARGET_PROPERTY:d3d8lib,INTERFACE_INCLUDE_DIRECTORIES>
    )
endif()

unset(_rts_pins)
