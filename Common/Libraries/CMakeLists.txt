# The libraries both games share. Target names start with c_. They are built once, without
# a game's define (RTS_GAME_GENERALS, RTS_GAME_ZEROHOUR).

# Libraries/Include: shared headers (Lib/BaseType.h, Lib/Trig.h). Every target gets them
# through rts_config.
add_library(c_libraries INTERFACE)
target_include_directories(c_libraries INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/Include")
target_link_libraries(rts_config INTERFACE c_libraries)

# Portable: built on every platform.
add_subdirectory(Source/Compression)

# Not ported yet: Windows only.
if(WIN32)
    add_subdirectory(Source/WWVegas/WWDownload)
    add_subdirectory(Source/EABrowserDispatch)
endif()
