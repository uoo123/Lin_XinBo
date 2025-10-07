# 要求该项目至少使用cmake3.15版本构建
cmake_minimum_required(VERSION 3.15)
# 项目名叫vector
project(vector)
# 搜索fmt库
# find_package(fmt REQUIRED)
# 项目会编译出名字为main的可执行文件，用到main.cpp
add_executable(main ../src/main.cpp)
# 相当于 -I include
target_include_directories(main PUBLIC include)
# 相当于 -l fmt
# target_link_libraries(main fmt::fmt)
