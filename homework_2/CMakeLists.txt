cmake_minimum_required(VERSION 3.10)
project(VectorImplementation)

# 设置C++标准
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 为clangd提供编译数据库
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# 包含头文件目录
include_directories(include)

# 显式指定源文件（避免GLOB匹配问题）
set(SOURCES
    src/Timer.cpp
    main/main.cpp  # 直接列出main.cpp，确保被包含
)

# 创建可执行文件
add_executable(vector_test ${SOURCES})

# Clang编译选项
if(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    target_compile_options(vector_test PRIVATE -Wall -Wextra -Wpedantic)
endif()
    