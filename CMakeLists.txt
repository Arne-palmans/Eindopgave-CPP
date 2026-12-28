cmake_minimum_required(VERSION 3.16)
project(DragonsLair VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release)
endif()

find_package(Threads REQUIRED)
enable_testing()

function(enable_warnings target)
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4)
    else()
        target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic)
    endif()
endfunction()

# Spelregels, zonder Qt en zonder in- of uitvoer.
add_library(dragonlair_core STATIC
    src/core/Adventurer.cpp
    src/core/AdventurerPouch.cpp
    src/core/BattleOracle.cpp
    src/core/Combat.cpp
    src/core/Creature.cpp
    src/core/DiceRoller.cpp
    src/core/Dungeon.cpp
    src/core/GameSession.cpp
    src/core/Merchant.cpp
    src/core/Monster.cpp
    src/core/SaveService.cpp
    src/core/Weapon.cpp
)
target_include_directories(dragonlair_core PUBLIC src/core)
target_include_directories(dragonlair_core SYSTEM PRIVATE third_party)
target_link_libraries(dragonlair_core PUBLIC Threads::Threads)
enable_warnings(dragonlair_core)

# Consoleversie.
add_library(dragonlair_console_lib STATIC src/console/ConsoleGame.cpp)
target_include_directories(dragonlair_console_lib PUBLIC src/console)
target_link_libraries(dragonlair_console_lib PUBLIC dragonlair_core)
enable_warnings(dragonlair_console_lib)

add_executable(dragonlair_console src/console/main.cpp)
target_link_libraries(dragonlair_console PRIVATE dragonlair_console_lib)
enable_warnings(dragonlair_console)

# Unit tests voor de spelregels en de console.
add_executable(dragonlair_tests
    tests/TestMain.cpp
    tests/CombatTests.cpp
    tests/ContainerTests.cpp
    tests/GameSessionTests.cpp
    tests/SaveAndConsoleTests.cpp
)
target_include_directories(dragonlair_tests SYSTEM PRIVATE third_party)
target_link_libraries(dragonlair_tests PRIVATE dragonlair_console_lib)
enable_warnings(dragonlair_tests)
add_test(NAME rules COMMAND dragonlair_tests)

# Qt-versie met 3D-beeld. Zonder Qt blijven de console en de unit tests bruikbaar.
find_package(Qt6 6.2 QUIET COMPONENTS Widgets OpenGL OpenGLWidgets)
if(Qt6_FOUND)
    add_library(dragonlair_gui_lib STATIC
        src/gui/Animation.cpp
        src/gui/Application.cpp
        src/gui/Application.h
        src/gui/CombatOverlay.cpp
        src/gui/CombatOverlay.h
        src/gui/DungeonView.cpp
        src/gui/DungeonView.h
        src/gui/GameWindow.cpp
        src/gui/GameWindow.h
        src/gui/MonsterModel.cpp
        src/gui/OracleWorker.cpp
        src/gui/OracleWorker.h
        src/gui/PrimitiveMesh.cpp
        src/gui/ShopDialog.cpp
        src/gui/ShopDialog.h
    )
    set_target_properties(dragonlair_gui_lib PROPERTIES AUTOMOC ON)
    target_include_directories(dragonlair_gui_lib PUBLIC src/gui)
    target_link_libraries(dragonlair_gui_lib PUBLIC
        dragonlair_core Qt6::Widgets Qt6::OpenGL Qt6::OpenGLWidgets)
    enable_warnings(dragonlair_gui_lib)

    add_executable(dragonlair WIN32 src/gui/main.cpp)
    target_link_libraries(dragonlair PRIVATE dragonlair_gui_lib)
    enable_warnings(dragonlair)

    find_package(Qt6 QUIET COMPONENTS Test)
    if(Qt6Test_FOUND)
        add_executable(dragonlair_gui_tests tests/GuiTests.cpp)
        set_target_properties(dragonlair_gui_tests PROPERTIES AUTOMOC ON)
        target_link_libraries(dragonlair_gui_tests PRIVATE dragonlair_gui_lib Qt6::Test)
        enable_warnings(dragonlair_gui_tests)
        add_test(NAME gui COMMAND dragonlair_gui_tests)
    endif()
else()
    message(WARNING "Qt 6 niet gevonden: enkel de consoleversie en de unit tests worden gebouwd.")
endif()
