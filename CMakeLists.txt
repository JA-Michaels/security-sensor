cmake_minimum_required(VERSION 3.10.0)

project(security-sensor VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

FetchContent_Declare(
    ftxui
    GIT_REPOSITORY https://github.com/ArthurSonzogni/FTXUI.git
    GIT_TAG v7.0.3
)

FetchContent_MakeAvailable(ftxui)

find_package(PkgConfig REQUIRED)
pkg_check_modules(GPIOD REQUIRED IMPORTED_TARGET libgpiodcxx)

add_executable(security-sensor
    main.cpp
    src/components/Servo.cpp
    src/components/UltrasonicSensor.cpp
    src/view/MeasurementGrid.cpp
    src/uart/UART.cpp
    src/model/Grid.cpp
    src/controller/Controller.cpp)

target_include_directories(security-sensor PRIVATE
    src/components
    src/model
    src/view
    src/uart
    src/controller)

target_link_libraries(security-sensor PRIVATE
    PkgConfig::GPIOD
    ftxui::screen
    ftxui::dom
    ftxui::component)

