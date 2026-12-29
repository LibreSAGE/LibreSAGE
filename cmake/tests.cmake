# Unit tests with GoogleTest (RTS_BUILD_TESTS, the vcpkg manifest feature "tests"). The
# sources are in Common/Tests; those that need the engine are built by each game, in
# Code/Tests. ctest runs them (Windows builds made
# on Linux through CMAKE_CROSSCOMPILING_EMULATOR).

find_package(GTest CONFIG REQUIRED)
include(GoogleTest)
enable_testing()

# rts_add_test(<target> SOURCES <files...> [LIBRARIES <targets...>] [INCLUDES <dirs...>] [RESOURCE_LOCK <name>])
# With a RESOURCE_LOCK, "ctest -j" does not run the tests at the same time.
function(rts_add_test target)
    cmake_parse_arguments(PARSE_ARGV 1 arg "" "RESOURCE_LOCK" "SOURCES;LIBRARIES;INCLUDES")
    add_executable(${target} ${arg_SOURCES})
    target_link_libraries(${target} PRIVATE rts_config GTest::gtest_main ${arg_LIBRARIES})
    target_include_directories(${target} PRIVATE ${arg_INCLUDES})
    # Listed when ctest runs, not after the build: the build may not be able to run them.
    set(properties)
    if(arg_RESOURCE_LOCK)
        set(properties PROPERTIES RESOURCE_LOCK ${arg_RESOURCE_LOCK})
    endif()
    # The first start of a large Debug program can take longer than the default of 5 seconds.
    gtest_discover_tests(${target} TEST_PREFIX "${target}." DISCOVERY_MODE PRE_TEST NO_PRETTY_VALUES
        DISCOVERY_TIMEOUT 60
        ${properties})
endfunction()
