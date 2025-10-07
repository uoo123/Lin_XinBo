#include "../include/custom.h"
#include <iostream>

int main() {
    custom::Vector<int> vec; 
    {
        custom::Timer timer; 
        for(int i = 0; i < 10000; i++) { 
            vec.push_back(i); 
        }
    } 
    std::cout << "Push complete!" << std::endl << std::endl; 
    {
        custom::Timer timer; 
        for (int i = 0; i < 10000; i++) { 
            vec[i] += 1; 
        } 
    } 
    std::cout << "Modify complete!" << std::endl << std::endl; 
    { 
        custom::Timer timer; 
        for (int i = 0; i < 10000; i++) { 
            vec.pop_back(); 
        } 
    }
    std::cout << "Delete complete!" << std::endl << std::endl; 
    std::cout << "The current size of vector is " << vec.size() << std::endl << std::endl; 
    if(vec.empty()) { 
        std::cout << "Empty!\n"; 
    } else { 
        std::cout << "Not empty!\n";
    }
    return 0;
}