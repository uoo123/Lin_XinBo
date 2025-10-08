#include "timer.hpp"
using namespace custom;

void Timer::start() { start_time = std::chrono::high_resolution_clock::now(); }

void Timer::stop() { end_time = std::chrono::high_resolution_clock::now(); }

double Timer::elapsed_ms() const {
  auto duration = std::chrono::duration_cast<std::chrono::microseconds>(
      end_time - start_time);
  return duration.count() / 1000.0;
}

void Timer::reset() {
  start_time = end_time = std::chrono::high_resolution_clock::now();
}
