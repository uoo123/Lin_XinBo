cmake_minimum_required(VERSION 3.10)
project(CustomVector)

set(CMAKE_CXX_STANDARD 11)

include_directories(include)

add_executable(main src/timer.cpp main.cpp)
