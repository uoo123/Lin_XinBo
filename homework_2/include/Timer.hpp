#ifndef TIMER_HPP_
#define TIMER_HPP_

#include <chrono>
#include <iostream>
#include <time.h>

namespace custom
{
class Timer
{
  private:
    std::chrono::high_resolution_clock::time_point start;

  public:
    Timer();
    ~Timer();
};

} // namespace custom

#endif
