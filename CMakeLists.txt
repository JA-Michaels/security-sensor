cmake_minimum_required(VERSION 3.10.0)

project(security-sensor VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(security-sensor main.cpp
    src/components/Component.h
    src/components/Servo.h
    src/components/Servo.cpp
    src/components/UltrasonicSensor.h
    src/components/UltrasonicSensor.cpp
    src/timing/CallbackTimer.h
    src/timing/CallbackTimer.cpp)

