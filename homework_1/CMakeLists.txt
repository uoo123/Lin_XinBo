 HEAD
cmake_minimum_required(VERSION 3.10)
project(HelloWorld)

# 设置C++标准
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# 查找OpenCV库
find_package(OpenCV REQUIRED)

# 显示找到的OpenCV版本
message(STATUS "Found OpenCV version: ${OpenCV_VERSION}")

# 添加可执行文件（使用新名称hello_world）
add_executable(hello_world hello_world.cpp)

# 链接OpenCV库（目标名称同步改为hello_world）
target_link_libraries(hello_world ${OpenCV_LIBS})
    

 origin/Liu_HongYuan
