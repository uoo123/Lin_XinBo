#include <chrono>
#include <iostream>

namespace custom
{
    class Timer 
    {
    public:
        Timer();

        ~Timer();

        void reset();

        double elapsed();

    private:
        std::chrono::time_point<std::chrono::high_resolution_clock> start_;  // 计时
    };
}