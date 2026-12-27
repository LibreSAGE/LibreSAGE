# W3D shaders (Zero Hour), from wwshade.dsp.
add_library(z_wwshade STATIC)

target_sources(z_wwshade PRIVATE
    shddef.cpp
    shddeffactory.cpp
    shddefmanager.cpp
    shdforcelinks.cpp
    shdhwshader.cpp
    shdinterface.cpp
    shdlib.cpp
    shdloader.cpp
    shdmesh.cpp
    shdrenderer.cpp
    shdsubmesh.cpp
    shdclassids.h
    shddef.h
    shddeffactory.h
    shddefmanager.h
    shdforcelinks.h
    shdhw_constants.h
    shdhwshader.h
    shdinterface.h
    shdloader.h
    shdmesh.h
    shdrenderer.h
    shdsubmesh.h
    shdsimple.cpp
    shdsimple.h
    shd6bumpspec.cpp
    shd6bumpspec.h
    shd6bumpspec_constants.h
    shd7bumpspec.cpp
    shd7bumpspec.h
    shd7bumpspec_constants.h
    shd8bumpspec.cpp
    shd8bumpspec.h
    shd8bumpspec_constants.h
    shdbumpspec.cpp
    shdbumpspec.h
    shd6bumpdiff.cpp
    shd6bumpdiff.h
    shd6bumpdiff_constants.h
    shd7bumpdiff.cpp
    shd7bumpdiff.h
    shd7bumpdiff_constants.h
    shd8bumpdiff.cpp
    shd8bumpdiff.h
    shd8bumpdiff_constants.h
    shdbumpdiff.cpp
    shdbumpdiff.h
    shdglossmask.cpp
    shdglossmask.h
    shdcubemap.cpp
    shdcubemap.h
    shdlegacyw3d.cpp
    shdlegacyw3d.h
)

target_include_directories(z_wwshade PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_compile_definitions(z_wwshade PRIVATE
    $<$<CONFIG:Release>:_MBCS;_LIB>
    $<$<CONFIG:Debug>:_MBCS;_LIB;WWDEBUG>
    $<$<CONFIG:Internal>:WINVER=0x400;WWDEBUG>
)

target_link_libraries(z_wwshade
    PUBLIC
        c_ww3d2
        c_wwsaveload
        c_wwlib
        c_wwmath
        c_wwdebug
        rts_d3d8
    PRIVATE
        rts_config
)

# The library names of the original project.
set_target_properties(z_wwshade PROPERTIES
    OUTPUT_NAME WWShade
    OUTPUT_NAME_DEBUG WWShadeDebug
    OUTPUT_NAME_INTERNAL WWShadeInternal
)

# Code generation as in the original project: wwshade.dsp builds without automatic inlining.
set_target_properties(z_wwshade PROPERTIES RTS_NO_AUTO_INLINE ON)

# shdpp.exe (shipped with the sources) compiles each shader to <shader>_code.h; where Windows
# programs don't run, shdpp.cpp does the same.
if(WIN32)
    set(shdpp ${CMAKE_CROSSCOMPILING_EMULATOR} ${CMAKE_CURRENT_SOURCE_DIR}/shdpp.exe)
else()
    add_executable(z_shdpp shdpp.cpp)
    set_target_properties(z_shdpp PROPERTIES OUTPUT_NAME shdpp)
    set(shdpp z_shdpp)
endif()

set(shaders
    shd6bumpspec.vsh
    shd7bumpspecpass0.vsh
    shd7bumpspecpass1.vsh
    shd8bumpspec.psh
    shd8bumpspec.vsh
    shd8ssbumpspec.psh
    shd8ssbumpspec.vsh
    shd6bumpdiff.vsh
    shd7bumpdiffpass0.vsh
    shd7bumpdiffpass1.vsh
    shd8bumpdiff.psh
    shd8bumpdiff.vsh
    shd8ssbumpdiff.psh
    shd8ssbumpdiff.vsh
)
foreach(shader IN LISTS shaders)
    add_custom_command(
        OUTPUT ${shader}_code.h
        COMMAND ${CMAKE_COMMAND} -E copy_if_different ${CMAKE_CURRENT_SOURCE_DIR}/${shader} ${shader}
        COMMAND ${shdpp} ${shader}
        MAIN_DEPENDENCY ${shader}
        VERBATIM
    )
    target_sources(z_wwshade PRIVATE ${CMAKE_CURRENT_BINARY_DIR}/${shader}_code.h)
endforeach()
target_include_directories(z_wwshade PRIVATE ${CMAKE_CURRENT_BINARY_DIR})
