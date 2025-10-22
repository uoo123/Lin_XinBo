#ifndef CUSTOM_TIMER_H
#define CUSTOM_TIMER_H

#include <chrono>
#include <iostream>

namespace custom {

class Timer {
private:
    std::chrono::time_point<std::chrono::high_resolution_clock> start_time_;
    const char* message_;

public:
    explicit Timer(const char* msg = "");
    ~Timer();
};

} // namespace custom

#endif // CUSTOM_TIMER_H