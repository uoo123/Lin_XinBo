#include"../include/Timer.h"
custom::Timer::Timer(){
    start = std::chrono::high_resolution_clock::now();//获取当前时间    
}
custom::Timer::~Timer(){
        auto end=std::chrono::high_resolution_clock::now();//结束时间
        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end-start);
                                    //时间转换函数               //成毫秒
        std::cout<<"It costs " << duration.count()/1000.0<<" ms"<<std::endl;
                                //无法直接输出对象，要转换成合适数值类型
}     