qt_add_executable(PokePlusUiTest PokePlusUiTest.cpp)
set_target_properties(PokePlusUiTest PROPERTIES AUTOMOC ON MACOSX_BUNDLE OFF)
target_link_libraries(PokePlusUiTest PRIVATE PokePlusUi Qt6::Test)

add_test(NAME PokePlusUiTest COMMAND PokePlusUiTest)
set_tests_properties(PokePlusUiTest PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
