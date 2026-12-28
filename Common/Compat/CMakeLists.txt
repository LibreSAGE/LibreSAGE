# Compatibility headers: replacements for the x86 inline assembly and for compiler
# intrinsics that not every compiler has. Every target gets them through rts_config.
add_library(rts_compat INTERFACE)
target_include_directories(rts_compat INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(rts_config INTERFACE rts_compat)
# Unix: substitutes for the Windows headers that the code includes (mmsystem.h, ddraw.h).
if(UNIX)
    target_include_directories(rts_compat INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/unix")
endif()
# The wide characters of the game (unicode_compat.h).
if(RTS_ICU)
    target_compile_definitions(rts_compat INTERFACE RTS_ICU)
    target_link_libraries(rts_compat INTERFACE ICU::io ICU::i18n ICU::uc ICU::data)
elseif(UNIX)
    message(FATAL_ERROR "RTS_ICU is needed here: wchar_t is not UTF-16.")
endif()

# Direct3D 8: from DXVK, with our D3DX 8 (d3dx8/, as DXVK has none), or from the DirectX 8
# SDK. The libraries that render link rts_d3d8.
add_library(rts_d3d8 INTERFACE)
if(RTS_DXVK)
    add_library(rts_d3dx8 STATIC
        d3dx8/d3dx8.cpp
        d3dx8/d3dx8.h
        d3dx8/d3dx8core.h
        d3dx8/d3dx8math.h
        d3dx8/d3dx8tex.h
    )
    target_include_directories(rts_d3dx8 PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/d3dx8")
    if(UNIX)
        # DXVK Native's windows.h and d3d8.h with what the renderer needs in addition (the
        # Win32 functions on top of SDL3, constants of the DirectX 8 SDK). Its include
        # folder comes before DXVK's.
        add_library(rts_dxvk_win32 STATIC
            dxvk/d3d8.h
            dxvk/windows.h
            dxvk/windows_compat.cpp
            dxvk/windows_system.cpp
        )
        target_include_directories(rts_dxvk_win32 PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/dxvk")
        # The Windows headers exist: win.h includes them.
        target_compile_definitions(rts_dxvk_win32 PUBLIC RTS_DXVK)
        target_link_libraries(rts_dxvk_win32 PUBLIC rts_compat DXVK::d3d8 PRIVATE SDL3::SDL3 ${CMAKE_DL_LIBS})
        if(RTS_FONTCONFIG)
            target_compile_definitions(rts_dxvk_win32 PRIVATE RTS_FONTCONFIG)
            target_link_libraries(rts_dxvk_win32 PRIVATE Fontconfig::Fontconfig)
        endif()
        target_link_libraries(rts_d3dx8 PUBLIC rts_dxvk_win32)
    else()
        target_link_libraries(rts_d3dx8 PUBLIC DXVK::d3d8)
    endif()
    target_link_libraries(rts_d3d8 INTERFACE rts_d3dx8)
elseif(TARGET min-dx8-sdk::dx8)
    target_link_libraries(rts_d3d8 INTERFACE min-dx8-sdk::dx8)
endif()
