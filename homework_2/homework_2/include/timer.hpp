// #ifndef TIMER_HPP
// #define TIMER_HPP

// #include <chrono>
// #include <iostream>

// namespace custom {

// class Timer {
// public:
//     Timer();
//     ~Timer();

// private:
//     std::chrono::time_point<std::chrono::high_resolution_clock> start_time;
// };

// } // namespace custom

// #endif
#ifndef TIMER_HPP
#define TIMER_HPP

#include <chrono>
#include <iostream>
namespace custom {

class Timer {
private:
    std::chrono::steady_clock::time_point start_time;  // 明确使用 steady_clock
    
public:
    Timer();
    ~Timer();
};

} // namespace custom

#endif // TIMER_HPP