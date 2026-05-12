cmake_minimum_required(VERSION 3.16)

project(
    QtStarterApp
    VERSION 0.1.0
    DESCRIPTION "Small Qt Widgets starter app"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

include(CTest)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_library(MyProjectCore STATIC
    src/ApplicationController.cpp
    src/DemoSections.cpp
    src/MainWindow.cpp
    src/public.cpp
)

target_include_directories(MyProjectCore
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(MyProjectCore
    PUBLIC
        Qt6::Widgets
)

target_compile_features(MyProjectCore
    PUBLIC
        cxx_std_17
)

add_executable(QtStarterApp
    src/main.cpp
)

target_link_libraries(QtStarterApp
    PRIVATE
        MyProjectCore
)

if(BUILD_TESTING)
    find_package(Qt6 REQUIRED COMPONENTS Test)

    add_executable(MyProjectTests
        tests/test_public_api.cpp
    )

    target_link_libraries(MyProjectTests
        PRIVATE
            MyProjectCore
            Qt6::Test
    )

    add_test(
        NAME MyProjectTests
        COMMAND MyProjectTests
    )
endif()
