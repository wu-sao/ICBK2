cmake_minimum_required(VERSION 3.10)
project(GreenBallDetect)

set(CMAKE_CXX_STANDARD 11)
find_package(OpenCV REQUIRED)
include_directories(${OpenCV_INCLUDE_DIRS})

add_executable(detect src/detect.cpp)
target_link_libraries(detect ${OpenCV_LIBS})
