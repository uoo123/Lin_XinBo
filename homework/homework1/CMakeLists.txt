cmake_minimum_required(VERSION 3.10)
project(OpenCVHelloWorld)

# 设置 C++ 标准
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 查找 OpenCV 包
find_package(OpenCV REQUIRED)

# 包含头文件目录
include_directories(${OpenCV_INCLUDE_DIRS})

# 创建可执行文件
file(GLOB SOURCES "src/*.cpp")
add_executable(OpenCVHelloWorld ${SOURCES})
# 链接 OpenCV 库
target_link_libraries(OpenCVHelloWorld ${OpenCV_LIBS})

# 在 macOS 上添加额外设置
if(APPLE)
    target_link_libraries(OpenCVHelloWorld "-framework Cocoa")
endif()
