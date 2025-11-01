// #include "../include/timer.hpp"
// #include <cstddef> 
// #include <iostream>
 

// namespace custom {

// Timer::Timer() {
//     start_time = std::chrono::high_resolution_clock::now();
// }

// Timer::~Timer() {
//     auto end_time = std::chrono::high_resolution_clock::now();
//     std::chrono::duration<double, std::milli> duration = end_time - start_time;
//     std::cout << "It costs " << duration.count() << "ms\n";
// }

// } // namespace custom
#include "../include/timer.hpp"
#include <iostream>

namespace custom {

Timer::Timer() {
    start_time = std::chrono::steady_clock::now();
}

Timer::~Timer() {
    auto end_time = std::chrono::steady_clock::now();
    std::chrono::duration<double, std::milli> duration = end_time - start_time;
    std::cout << "It costs " << duration.count() << "ms\n";
}

} // namespace custom