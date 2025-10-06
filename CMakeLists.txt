cmake_minimum_required(VERSION 3.10)

project(OpenCVHelloWorld)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenCV REQUIRED)

message(STATUS "OpenCV version: ${OpenCV_VERSION}")
message(STATUS "OpenCV include path: ${OpenCV_INCLUDE_DIRS}")
message(STATUS "OpenCV libraries: ${OpenCV_LIBS}")

add_executable(opencv_hello main.cpp)

target_link_libraries(opencv_hello ${OpenCV_LIBS})

target_include_directories(opencv_hello PRIVATE ${OpenCV_INCLUDE_DIRS})

