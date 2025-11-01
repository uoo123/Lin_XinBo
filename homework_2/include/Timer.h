 // Timer

#include<iostream>
#include<chrono>
namespace custom{

class Timer{
private:
    std::chrono::time_point<std::chrono::high_resolution_clock>start;
                //类型名，类似int         //类型名

public:
    //计时
    Timer();
    ~Timer();                      
};
}
