#include "Timer.hpp"
using namespace custom;

Timer::Timer()
{
    this->start = std::chrono::high_resolution_clock::now();
}

Timer::~Timer()
{
    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
    std::cout << "It costs " << duration.count()/1000.0f << " ms" << std::endl;
}
