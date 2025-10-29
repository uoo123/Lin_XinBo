#include<iostream>
#include<chrono>   //C++标准库中的chrono时间库

namespace custom
{
    class Timer
    {
public:
    std::chrono::time_point<std::chrono::steady_clock>start, end;  //不能省略strat 和end的类型，所以写time_point
	std::chrono::duration<float> duration; //创建持续时间
    Timer();
    ~Timer();
    };
}