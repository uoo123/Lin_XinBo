#include "custom/timer.h"

namespace custom {

Timer::Timer(const char* msg) : message_(msg) {
    start_time_ = std::chrono::high_resolution_clock::now();
}

Timer::~Timer() {
    auto end_time = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(
        end_time - start_time_);
    double milliseconds = duration.count() / 1000.0;
    std::cout << "It costs " << milliseconds << "ms" << std::endl;
    if (message_ && message_[0] != '\0') {
        std::cout << message_ << std::endl;
    }
}

} // namespace custom
