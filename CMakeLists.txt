cmake_minimum_required(VERSION 3.25)

project(PokePlusUi VERSION 0.1.0 LANGUAGES CXX)

# Tests build by default only when this repo is built on its own (not as an app's External/PokePlusUi).
option(POKEPLUSUI_TESTS "Build the PokePlusUi tests" ${PROJECT_IS_TOP_LEVEL})
option(POKEPLUSUI_DEMO "Build the PokePlusUi demo window" OFF)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_compile_options("$<$<CXX_COMPILER_ID:MSVC>:/utf-8>")

# 6.8: QStyleHints::setColorScheme.
find_package(Qt6 6.8 REQUIRED COMPONENTS Core Gui Widgets)

add_library(PokePlusUi STATIC
    PokePlusUi/Frame.cpp
    PokePlusUi/Frame.hpp
    PokePlusUi/Palette.cpp
    PokePlusUi/Palette.hpp
    PokePlusUi/PokePlusUi.hpp
    PokePlusUi/SettingsDialog.cpp
    PokePlusUi/SettingsDialog.hpp
    PokePlusUi/Style.cpp
    PokePlusUi/Style.hpp
    PokePlusUi/Widgets.cpp
    PokePlusUi/Widgets.hpp
)
set_target_properties(PokePlusUi PROPERTIES AUTOMOC ON)
# Apps include <PokePlusUi/Frame.hpp> etc.
target_include_directories(PokePlusUi PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(PokePlusUi PUBLIC Qt6::Core Qt6::Gui Qt6::Widgets)

if (POKEPLUSUI_TESTS)
    find_package(Qt6 6.8 REQUIRED COMPONENTS Test)
    enable_testing()
    add_subdirectory(Test)
endif ()

if (POKEPLUSUI_DEMO)
    add_subdirectory(demo)
endif ()
