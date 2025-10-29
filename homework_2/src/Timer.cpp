#include"../include/Timer.h"
#include<chrono>
#include<iostream>


namespace custom{

   
    Timer::Timer() // 创建初始时刻
    {
         start = std::chrono::steady_clock::now();
    }
    Timer::~Timer() //创建结束时刻
    {
         end = std::chrono::steady_clock::now();
         duration = end - start;
         float ms = duration.count()*1000.0f;  //转化成毫秒
         std::cout<<"耗时"<<ms<<"ms"<<std::endl;
    }
}
