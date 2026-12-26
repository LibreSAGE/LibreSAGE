# Westwood base library of both games (Zero Hour's revision), from wwlib.dsp.
add_library(c_wwlib STATIC)

# The $<$<PLATFORM_ID:Windows>:...> files use Windows APIs only: DirectDraw surfaces, the
# keyboard and message loop, resources of a module, the monochrome debug display, the registry, COM, the structured
# exception handler and the like.
target_sources(c_wwlib PRIVATE
    _convert.cpp
    $<$<PLATFORM_ID:Windows>:_mono.cpp>
    argv.cpp
    b64pipe.cpp
    b64straw.cpp
    base64.cpp
    blit.cpp
    blowfish.cpp
    buff.cpp
    bufffile.cpp
    chunkio.cpp
    $<$<PLATFORM_ID:Windows>:convert.cpp>
    $<$<PLATFORM_ID:Windows>:cpudetect.cpp>
    crc.cpp
    cstraw.cpp
    data.cpp
    $<$<PLATFORM_ID:Windows>:ddraw.cpp>
    $<$<PLATFORM_ID:Windows>:dsurface.cpp>
    $<$<PLATFORM_ID:Windows>:except.cpp>
    fastallocator.cpp
    ffactory.cpp
    gcd_lcm.cpp
    hash.cpp
    hsv.cpp
    ini.cpp
    int.cpp
    jshell.cpp
    $<$<PLATFORM_ID:Windows>:keyboard.cpp>
    $<$<PLATFORM_ID:Windows>:launchweb.cpp>
    lcw.cpp
    load.cpp
    mixfile.cpp
    $<$<PLATFORM_ID:Windows>:mono.cpp>
    mpmath.cpp
    $<$<PLATFORM_ID:Windows>:mpu.cpp>
    $<$<PLATFORM_ID:Windows>:msgloop.cpp>
    multilist.cpp
    mutex.cpp
    nstrdup.cpp
    palette.cpp
    pcx.cpp
    pipe.cpp
    pk.cpp
    ramfile.cpp
    random.cpp
    rawfile.cpp
    rc4.cpp
    $<$<PLATFORM_ID:Windows>:rcfile.cpp>
    readline.cpp
    realcrc.cpp
    refcount.cpp
    $<$<PLATFORM_ID:Windows>:registry.cpp>
    rgb.cpp
    rle.cpp
    rndstrng.cpp
    sampler.cpp
    sha.cpp
    slnode.cpp
    srandom.cpp
    stimer.cpp
    straw.cpp
    strtok_r.cpp
    systimer.cpp
    tagblock.cpp
    targa.cpp
    textfile.cpp
    $<$<PLATFORM_ID:Windows>:tgatodxt.cpp>
    thread.cpp
    trim.cpp
    vector.cpp
    $<$<PLATFORM_ID:Windows>:verchk.cpp>
    widestring.cpp
    $<$<PLATFORM_ID:Windows>:win.cpp>
    $<$<PLATFORM_ID:Windows>:wwcomutil.cpp>
    wwfile.cpp
    wwfont.cpp
    wwstring.cpp
    xpipe.cpp
    xstraw.cpp
    xsurface.cpp
    _mono.h
    always.h
    argv.h
    b64pipe.h
    b64straw.h
    base64.h
    binheap.h
    bittype.h
    blit.h
    blitter.h
    bool.h
    borlandc.h
    bound.h
    bsearch.h
    bsurface.h
    buff.h
    bufffile.h
    callbackhook.h
    chunkio.h
    convert.h
    cpudetect.h
    crc.h
    cstraw.h
    data.h
    dsurface.h
    fastallocator.h
    ffactory.h
    font.h
    gcd_lcm.h
    hash.h
    hashcalc.h
    hashlist.h
    hashtemplate.h
    iff.h
    index.h
    ini.h
    inisup.h
    int.h
    iostruct.h
    keyboard.h
    launchweb.h
    lcw.h
    listnode.h
    mempool.h
    mixfile.h
    mono.h
    monodrvr.h
    mpmath.h
    mpu.h
    msgloop.h
    multilist.h
    mutex.h
    notifier.h
    nstrdup.h
    ntree.h
    palette.h
    pcx.h
    pipe.h
    pk.h
    point.h
    ramfile.h
    random.h
    rawfile.h
    rc4.h
    rcfile.h
    readline.h
    realcrc.h
    ref_ptr.h
    refcount.h
    registry.h
    rgb.h
    rle.h
    rndstraw.h
    rndstrng.h
    rng.h
    rsacrypt.h
    sampler.h
    sha.h
    shapeset.h
    sharebuf.h
    signaler.h
    simplevec.h
    slist.h
    slnode.h
    srandom.h
    stl.h
    straw.h
    strtok_r.h
    surface.h
    surfrect.h
    systimer.h
    tagblock.h
    targa.h
    textfile.h
    tgatodxt.h
    thread.h
    timer.h
    trackwin.h
    trect.h
    trim.h
    uarray.h
    vector.h
    verchk.h
    visualc.h
    watcom.h
    widestring.h
    win.h
    wwcomutil.h
    wwfile.h
    wwstring.h
    xmouse.h
    xpipe.h
    xstraw.h
    xsurface.h
)

target_include_directories(c_wwlib PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/..
)

target_compile_definitions(c_wwlib PRIVATE
    WINVER=0x400
    WIN32_LEAN_AND_MEAN
    REGEX_MALLOC
    STDC_HEADERS
)

target_link_libraries(c_wwlib
    PUBLIC
        c_wwdebug
    PRIVATE
        rts_config
)

# ThreadClass, MutexClass and CriticalSectionClass use pthreads on Unix.
if(UNIX)
    find_package(Threads REQUIRED)
    target_link_libraries(c_wwlib PUBLIC Threads::Threads)
endif()

# The library names of the original project.
set_target_properties(c_wwlib PROPERTIES
    OUTPUT_NAME WWLib
    OUTPUT_NAME_DEBUG WWLibdebug
    OUTPUT_NAME_INTERNAL WWLibInternal
)

# VC6 code generation as in the original project (automatic precompiled headers).
rts_target_vc6_auto_pch(c_wwlib)
