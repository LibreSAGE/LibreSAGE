# Unit tests with GoogleTest (RTS_BUILD_TESTS, the vcpkg manifest feature "tests"). The
# sources are in Common/Tests; those that need the engine are built by each game, in
# Code/Tests. ctest runs them (Windows builds made
# on Linux through CMAKE_CROSSCOMPILING_EMULATOR).

find_package(GTest CONFIG REQUIRED)
include(GoogleTest)
enable_testing()

# rts_add_test(<target> SOURCES <files...> [LIBRARIES <targets...>] [INCLUDES <dirs...>] [RESOURCE_LOCK <name> [UNLOCKED <filter>]])
# With a RESOURCE_LOCK, "ctest -j" does not run the tests at the same time, except those that match
# the filter (as in --gtest_filter).
function(rts_add_test target)
    cmake_parse_arguments(PARSE_ARGV 1 arg "" "RESOURCE_LOCK;UNLOCKED" "SOURCES;LIBRARIES;INCLUDES")
    add_executable(${target} ${arg_SOURCES})
    target_link_libraries(${target} PRIVATE rts_config GTest::gtest_main ${arg_LIBRARIES})
    target_include_directories(${target} PRIVATE ${arg_INCLUDES})
    # Listed when ctest runs, not after the build: the build may not be able to run them.
    # The first start of a large Debug program can take longer than the default of 5 seconds.
    set(options TEST_PREFIX "${target}." DISCOVERY_MODE PRE_TEST NO_PRETTY_VALUES DISCOVERY_TIMEOUT 60)
    if(NOT arg_RESOURCE_LOCK)
        gtest_discover_tests(${target} ${options})
        return()
    endif()
    set(locked)
    if(arg_UNLOCKED)
        gtest_discover_tests(${target} ${options} TEST_FILTER "${arg_UNLOCKED}" TEST_LIST ${target}_UNLOCKED)
        set(locked TEST_FILTER "-${arg_UNLOCKED}")
    endif()
    gtest_discover_tests(${target} ${options} ${locked} PROPERTIES RESOURCE_LOCK ${arg_RESOURCE_LOCK})
endfunction()
