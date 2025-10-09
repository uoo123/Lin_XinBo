cmake_minimum_required(VERSION 3.10)
project(OpenCVHelloWorld)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenCV REQUIRED)
include_directories(${OpenCV_INCLUDE_DIRS})

add_executable(hello_opencv src/main.cpp)
target_link_libraries(hello_opencv ${OpenCV_LIBS})

message(STATUS"OpenCV library status:")
message(STATUS"    version:${OpenCV_VERSION}")
message(STATUS"    libraries:${OpenCV_LIBS}")
message(STATUS"    include path:${OpenCV_INCLUDE_DIRS}")
