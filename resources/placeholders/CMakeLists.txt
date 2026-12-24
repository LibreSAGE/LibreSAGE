# Placeholders for resources that the resource scripts embed and EA did not release: the
# bitmaps, cursor and sound of Autorun and patchgrabber, and Generals' splash screen
# (Install_Final.bmp; the game loads the real one from the install folder). 1x1 bitmaps,
# a copy of Autorun's arrow.cur and an empty WAV. The resource compiler finds them on the
# include path.
add_library(rts_tool_resources INTERFACE)
target_include_directories(rts_tool_resources INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}")
