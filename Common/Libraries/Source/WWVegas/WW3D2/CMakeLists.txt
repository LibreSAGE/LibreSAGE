# W3D rendering engine of both games (Zero Hour's revision), from ww3d2.dsp.
add_library(c_ww3d2 STATIC)

target_sources(c_ww3d2 PRIVATE
    aabtree.cpp
    aabtreebuilder.cpp
    agg_def.cpp
    animatedsoundmgr.cpp
    animobj.cpp
    assetmgr.cpp
    assetstatus.cpp
    bitmaphandler.cpp
    bmp2d.cpp
    boxrobj.cpp
    bwrender.cpp
    camera.cpp
    collect.cpp
    coltest.cpp
    composite.cpp
    dazzle.cpp
    ddsfile.cpp
    decalmsh.cpp
    decalsys.cpp
    distlod.cpp
    dx8caps.cpp
    dx8fvf.cpp
    dx8indexbuffer.cpp
    dx8polygonrenderer.cpp
    dx8renderer.cpp
    dx8rendererdebugger.cpp
    dx8texman.cpp
    dx8vertexbuffer.cpp
    dx8webbrowser.cpp
    dx8wrapper.cpp
    dynamesh.cpp
    font3d.cpp
    formconv.cpp
    framgrab.cpp
    hanim.cpp
    hanimmgr.cpp
    hcanim.cpp
    hlod.cpp
    hmdldef.cpp
    hmorphanim.cpp
    hrawanim.cpp
    htree.cpp
    htreemgr.cpp
    intersec.cpp
    layer.cpp
    light.cpp
    lightenvironment.cpp
    line3d.cpp
    linegrp.cpp
    mapper.cpp
    matinfo.cpp
    matpass.cpp
    matrixmapper.cpp
    mesh.cpp
    meshbuild.cpp
    meshdam.cpp
    meshgeometry.cpp
    meshmatdesc.cpp
    meshmdl.cpp
    meshmdlio.cpp
    metalmap.cpp
    missingtexture.cpp
    motchan.cpp
    nullrobj.cpp
    part_buf.cpp
    part_emt.cpp
    part_ldr.cpp
    pivot.cpp
    pointgr.cpp
    polyinfo.cpp
    predlod.cpp
    prim_anim.cpp
    projector.cpp
    proto.cpp
    render2d.cpp
    render2dsentence.cpp
    renderobjectrecycler.cpp
    rendobj.cpp
    rinfo.cpp
    ringobj.cpp
    scene.cpp
    segline.cpp
    seglinerenderer.cpp
    shader.cpp
    shattersystem.cpp
    snappts.cpp
    sortingrenderer.cpp
    soundrobj.cpp
    sphereobj.cpp
    static_sort_list.cpp
    statistics.cpp
    streak.cpp
    streakrender.cpp
    stripoptimizer.cpp
    surfaceclass.cpp
    texfcach.cpp
    texproject.cpp
    texture.cpp
    texturefilter.cpp
    textureloader.cpp
    texturethumbnail.cpp
    txt.cpp
    vertmaterial.cpp
    visrasterizer.cpp
    w3d_dep.cpp
    w3d_util.cpp
    w3dexclusionlist.cpp
    ww3d.cpp
    ww3dformat.cpp
    aabtree.h
    aabtreebuilder.h
    agg_def.h
    animatedsoundmgr.h
    animobj.h
    assetmgr.h
    assetstatus.h
    bitmaphandler.h
    bmp2d.h
    boxrobj.h
    bwrender.h
    camera.h
    collect.h
    colorspace.h
    coltest.h
    coltype.h
    composite.h
    dazzle.h
    ddsfile.h
    decalmsh.h
    decalsys.h
    distlod.h
    dllist.h
    dx8caps.h
    dx8fvf.h
    dx8indexbuffer.h
    dx8list.h
    dx8polygonrenderer.h
    dx8renderer.h
    dx8rendererdebugger.h
    dx8texman.h
    dx8vertexbuffer.h
    dx8webbrowser.h
    dx8wrapper.h
    dynamesh.h
    font3d.h
    formconv.h
    framgrab.h
    hanim.h
    hanimmgr.h
    hcanim.h
    hlod.h
    hmdldef.h
    hmorphanim.h
    hrawanim.h
    htree.h
    htreemgr.h
    intersec.h
    intersec.inl
    inttest.h
    layer.h
    light.h
    lightenvironment.h
    line3d.h
    linegrp.h
    mapper.h
    matinfo.h
    matpass.h
    matrixmapper.h
    mesh.h
    meshbuild.h
    meshdam.h
    meshgeometry.h
    meshmatdesc.h
    meshmdl.h
    metalmap.h
    missingtexture.h
    motchan.h
    nullrobj.h
    part_buf.h
    part_emt.h
    part_ldr.h
    pivot.h
    pointgr.h
    polyinfo.h
    predlod.h
    prim_anim.h
    projector.h
    proto.h
    proxy.h
    rddesc.h
    render2d.h
    render2dsentence.h
    renderobjectrecycler.h
    rendobj.h
    rinfo.h
    ringobj.h
    robjlist.h
    scene.h
    segline.h
    seglinerenderer.h
    shader.h
    shattersystem.h
    shdlib.h
    snappts.h
    sortingrenderer.h
    soundrobj.h
    sphereobj.h
    static_sort_list.h
    statistics.h
    streak.h
    streakrender.h
    stripoptimizer.h
    surfaceclass.h
    texfcach.h
    texproject.h
    texture.h
    texturefilter.h
    textureloader.h
    texturethumbnail.h
    txt.h
    vertmaterial.h
    visrasterizer.h
    w3d_dep.h
    w3d_file.h
    w3d_obsolete.h
    w3d_util.h
    w3derr.h
    w3dexclusionlist.h
    ww3d.h
    ww3dformat.h
    ww3dids.h
    ww3dtrig.h
)

# Windows only: the AVI movie capture (Video for Windows), and with Miles (32-bit) the sound
# render objects (WWAudio). They stay in the list for the order of the objects in the library.
if(NOT WIN32)
    set_source_files_properties(framgrab.cpp PROPERTIES HEADER_FILE_ONLY ON)
endif()
if(TARGET miles-sdk-stub::mss32)
    target_compile_definitions(c_ww3d2 PRIVATE RTS_MILES)
else()
    set_source_files_properties(soundrobj.cpp PROPERTIES HEADER_FILE_ONLY ON)
endif()

# The fonts with FreeType instead of GDI, the font files from fontconfig (render2dsentence.cpp).
# PUBLIC: they change the members of FontCharsClass.
if(RTS_FREETYPE)
    target_compile_definitions(c_ww3d2 PUBLIC RTS_FREETYPE)
    target_link_libraries(c_ww3d2 PUBLIC Freetype::Freetype)
endif()
if(RTS_FONTCONFIG)
    target_compile_definitions(c_ww3d2 PUBLIC RTS_FONTCONFIG)
    target_link_libraries(c_ww3d2 PUBLIC Fontconfig::Fontconfig)
endif()

target_include_directories(c_ww3d2 PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_include_directories(c_ww3d2 PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/../WWAudio
    # BrowserEngine.dll, the type library that dx8webbrowser.cpp imports (both games' Run
    # folders have the same file).
    ${PROJECT_SOURCE_DIR}/GeneralsMD/Run
)

target_compile_definitions(c_ww3d2 PRIVATE
    WINVER=0x400
    WIN32_LEAN_AND_MEAN
)

target_link_libraries(c_ww3d2
    PUBLIC
        c_wwlib
        c_wwmath
        c_wwdebug
        c_wwsaveload
        rts_d3d8
    PRIVATE
        rts_config
        $<TARGET_NAME_IF_EXISTS:miles-sdk-stub::mss32>
)

# The library names of the original project.
set_target_properties(c_ww3d2 PROPERTIES
    OUTPUT_NAME ww3d2
    OUTPUT_NAME_DEBUG ww3d2Debug
    OUTPUT_NAME_INTERNAL ww3d2Internal
)

# VC6 code generation as in the original project (automatic precompiled headers).
rts_target_vc6_auto_pch(c_ww3d2)
