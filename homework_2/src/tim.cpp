#include "tim.hpp"

using namespace custom;

Timer::Timer():start_(std::chrono::high_resolution_clock::now()) {}

Timer::~Timer()
{
    std::cout<< "It costs "<< this->elapsed()<<" ms"<<std::endl;
}

void Timer::reset()
{
    start_ = std::chrono::high_resolution_clock::now();
}

double Timer::elapsed()
{
    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> diff = end - start_;
    this->reset();
    return 1000 * diff.count();
}