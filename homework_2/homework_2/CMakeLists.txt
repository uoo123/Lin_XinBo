cmake_minimum_required(VERSION 3.10)
project(homework2)

set(CMAKE_CXX_STANDARD 11)

# 把头文件目录加进来
include_directories(include)

# 把 src 目录下所有 .cpp 收集起来（包括 main.cpp）
file(GLOB SOURCES "src/*.cpp" "main.cpp")

# 生成可执行文件
add_executable(main ${SOURCES})