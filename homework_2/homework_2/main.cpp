#include <cstddef>
#include <iostream>
#include "include/timer.hpp"
#include "include/vector.hpp"
#include "include/array.hpp"

using namespace std;

int main() {
    custom::Vector<int> vec;
    constexpr int TEST_SIZE = 10000;

    // Push test
    {
        custom::Timer timer;
        for (int i = 0; i < TEST_SIZE; i++) {
            vec.push_back(i);
        }
        cout << "Push complete! Size: " << vec.size() << "\n\n";
    }

    // Modify test
    {
        custom::Timer timer;
        for (size_t i = 0; i < vec.size(); i++) {
            vec[i] += 1;
        }
        cout << "Modify complete!\n\n";
    }

    // Delete test - 安全版本
    {
        custom::Timer timer;
        while (!vec.empty()) {
            vec.pop_back();
        }
        cout << "Delete complete!\n\n";
    }

    cout << "The current size of vector is " << vec.size() << "\n";
    if (vec.empty()) {
        cout << "Empty!\n";
    } else {
        cout << "Not empty!\n";
    }

    return 0;
}