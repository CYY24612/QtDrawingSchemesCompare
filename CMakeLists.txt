cmake_minimum_required(VERSION 3.16)
project(QtDrawingSchemesCompare LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt5 REQUIRED COMPONENTS Widgets OpenGL)

set(SOURCES
    src/main.cpp
    src/CodeComparePanel.cpp
    src/ControlPanel.cpp
    src/MainWindow.cpp
)

set(HEADERS
    src/DrawingTest.h
    src/CanvasImpl.h
    src/StatsOverlay.h
    src/CodeComparePanel.h
    src/ControlPanel.h
    src/MainWindow.h
    src/tests/PrimitivesTest.h
    src/tests/AnimationTest.h
    src/tests/PathTest.h
    src/tests/TextTest.h
    src/tests/TransformTest.h
    src/tests/Badge3DTest.h
    src/tests/MosaicTest.h
    src/tests/LightfallTest.h
)

add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})

if(MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE /utf-8)
endif()

target_include_directories(${PROJECT_NAME} PRIVATE src)

target_link_libraries(${PROJECT_NAME} PRIVATE Qt5::Widgets Qt5::OpenGL)
