#include "../include/Timer.hpp" // 包含头文件（注意路径：src到include的相对路径）
#include <iostream>

namespace custom {
// 构造函数：初始化开始时间为当前时间
Timer::Timer() : start_time(std::chrono::high_resolution_clock::now()) {}

// 析构函数：计算耗时并输出（单位：毫秒ms）
Timer::~Timer() {
    // 获取当前时间（结束时间）
    auto end_time = std::chrono::high_resolution_clock::now();
    // 计算时间差（纳秒），转换为毫秒（1ms = 1e6 ns）
    auto duration = std::chrono::duration_cast<std::chrono::nanoseconds>(end_time - start_time).count() / 1e6;
    // 按文档要求格式输出（如：It costs 0.122ms）
    std::cout << "It costs " << duration << "ms\n";
}
} // namespace custom
