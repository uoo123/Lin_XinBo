#ifndef TIMER_H
#define TIMER_H

#include <chrono>  


namespace custom {
class Timer {
public:
    
    Timer();
    
    ~Timer();

private:
    
    std::chrono::high_resolution_clock::time_point start_time;
};
} 

#endif 
