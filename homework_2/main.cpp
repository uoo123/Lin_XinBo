#include <iostream>
#include "custom/vector.h"
#include "custom/array.h"
#include "custom/timer.h"

int main() {
    std::cout << "=== Testing Vector ===" << std::endl;
    
    custom::Vector<int> vec;
    {
        custom::Timer timer;
        for(int i = 0; i < 10000; i++) {
            vec.push_back(i);
        }
    }
    std::cout << "Push complete!\n\n";
    
    {
        custom::Timer timer;
        for (int i = 0; i < 10000; i++) {
            vec[i] += 1;
        }
    }
    std::cout << "Modify complete!\n\n";
    
    {
        custom::Timer timer;
        for (int i = 0; i < 10000; i++) {
            vec.pop_back();
        }
    }
    std::cout << "Delete complete!\n\n";
    
    std::cout << "The current size of vector is " << vec.size() << "\n";
    if(vec.empty()) {
        std::cout << "Empty!\n";
    } else {
        std::cout << "Not empty!\n";
    }

    std::cout << "\n=== Testing Array ===" << std::endl;
    
    custom::Array<int, 10000> arr;
    {
        custom::Timer timer;
        for(int i = 0; i < 10000; i++) {
            arr[i] += i;
        }
    }
    std::cout << "Modify complete!\n\n";

    try {
        arr.at(1000000);
    } catch (const std::exception& ex) {
        std::cout << ex.what() << "\n\n";
    }

    std::cout << "The current size of array is " << arr.size() << "\n";
    {
        custom::Timer timer;
        for (int& num : arr) {
            num += 1;
        }
    }
    std::cout << "Traverse complete!\n\n";

    custom::Array<int, 10000> other_arr;
    {
        custom::Timer timer;
        other_arr = arr;
    }
    std::cout << "Deep copy complete!\n\n";

    return 0;
}
