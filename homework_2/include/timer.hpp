#ifndef __TIMER_HPP
#define __TIMER_HPP

#include<iostream>
#include<chrono>
#include <iomanip>

namespace custom{
    class Timer{
        private:
            std::chrono::time_point<std::chrono::high_resolution_clock> init;
        public:
            Timer():init(std::chrono::high_resolution_clock::now()){
            }

            ~Timer(){
                std::cout << std::fixed << std::setprecision(3);
                std::cout << "It costs " << get_ms() << "ms" << std::endl;
            }

            double get_ms(){
                auto now = std::chrono::high_resolution_clock::now();
                std::chrono::duration<double> elapsed_time = now - init;
                return (1000 * elapsed_time.count());
            }
    };
}

#endif
