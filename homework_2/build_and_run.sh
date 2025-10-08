#!/bin/bash

echo "=== Building Project ==="

# 创建build目录
mkdir -p build
cd build

# 使用CMake生成Makefile
echo "Generating Makefile..."
cmake ..

# 编译项目
echo "Compiling project..."
make

# 运行程序
echo "=== Running Program ==="
if [ -f bin/main ]; then
    ./bin/main
else
    echo "Error: Executable not found!"
    echo "Build might have failed. Please check the errors above."
    exit 1
fi
