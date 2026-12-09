# Every component in one framed window. ./build-mac.sh --demo, or:
#   QT_QPA_PLATFORM=offscreen build/demo/PokePlusUiDemo --grab <folder>   (PNGs in light and dark, then quits)
qt_add_executable(PokePlusUiDemo main.cpp)
set_target_properties(PokePlusUiDemo PROPERTIES AUTOMOC ON MACOSX_BUNDLE OFF)
target_link_libraries(PokePlusUiDemo PRIVATE PokePlusUi)
