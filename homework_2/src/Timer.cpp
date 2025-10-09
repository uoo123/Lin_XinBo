#include "../include/timer.h"
#include<iostream>
namespace custom {
Timer::Timer():
start_(std::chrono::high_resolution_clock::now()){}
Timer::~Timer(){
    auto end=std::chrono::high_resolution_clock::now();
    auto duration=std::chrono::duration_cast<std::chrono::microseconds>(end-start_).count()/1000.0;
    std::cout<<"It costs"<<duration<<"ms\n";
}
}