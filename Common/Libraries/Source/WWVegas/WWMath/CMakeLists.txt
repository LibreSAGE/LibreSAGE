# Westwood math library of both games (Zero Hour's revision), from wwmath.dsp.
add_library(c_wwmath STATIC)

target_sources(c_wwmath PRIVATE
    aabox.cpp
    aabtreecull.cpp
    cardinalspline.cpp
    catmullromspline.cpp
    colmath.cpp
    colmathaabox.cpp
    colmathaabtri.cpp
    colmathfrustum.cpp
    colmathline.cpp
    colmathobbobb.cpp
    colmathobbox.cpp
    colmathobbtri.cpp
    colmathplane.cpp
    colmathsphere.cpp
    cullsys.cpp
    curve.cpp
    euler.cpp
    frustum.cpp
    gridcull.cpp
    hermitespline.cpp
    lineseg.cpp
    lookuptable.cpp
    matrix3.cpp
    matrix3d.cpp
    matrix4.cpp
    obbox.cpp
    ode.cpp
    pot.cpp
    quat.cpp
    tcbspline.cpp
    tri.cpp
    v3_rnd.cpp
    vehiclecurve.cpp
    vp.cpp
    wwmath.cpp
    aabox.h
    aabtreecull.h
    aaplane.h
    cardinalspline.h
    castres.h
    catmullromspline.h
    colmath.h
    colmathaabox.h
    colmathfrustum.h
    colmathinlines.h
    colmathline.h
    colmathplane.h
    cullsys.h
    culltype.h
    curve.h
    euler.h
    frustum.h
    gridcull.h
    hermitespline.h
    lineseg.h
    lookuptable.h
    matrix3.h
    matrix3d.h
    matrix4.h
    obbox.h
    ode.h
    plane.h
    pot.h
    quat.h
    rect.h
    sphere.h
    tcbspline.h
    tri.h
    v3_rnd.h
    vector2.h
    vector2i.h
    vector3.h
    vector3i.h
    vector4.h
    vehiclecurve.h
    vp.h
    wwmath.h
    wwmathids.h
)

target_include_directories(c_wwmath PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_compile_definitions(c_wwmath PRIVATE
    WINVER=0x400
    WIN32_LEAN_AND_MEAN
    $<$<CONFIG:Debug>:G_CODE_BASE;DIRECTX>
)

target_link_libraries(c_wwmath
    PUBLIC
        c_wwlib
        c_wwdebug
        c_wwsaveload
    PRIVATE
        rts_config
)

# Matrix3D::Get_Inverse uses D3DX on Windows.
if(WIN32)
    target_link_libraries(c_wwmath PRIVATE min-dx8-sdk::dx8)
endif()

# The library names of the original project.
set_target_properties(c_wwmath PROPERTIES
    OUTPUT_NAME WWMath
    OUTPUT_NAME_DEBUG WWMathDebug
    OUTPUT_NAME_INTERNAL WWMathInternal
)

# VC6 code generation as in the original project (automatic precompiled headers).
rts_target_vc6_auto_pch(c_wwmath)
