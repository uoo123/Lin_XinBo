#include "Vector.hpp"
#include "timer.hpp"
#include <iostream>

int main() {
  custom::Vector<int> vec;
  custom::Timer timer;
  timer.start();
  for (int i = 0; i < 10000; i++) {
    vec.push_back(i);
  }
  timer.stop();
  std::cout << "It costs " << timer.elapsed_ms() << "ms\n";
  std::cout << "Push complete!\n\n";
  timer.reset();
  timer.start();
  for (int i = 0; i < 10000; i++) {
    vec[i] += 1;
  }
  timer.stop();
  std::cout << "It costs " << timer.elapsed_ms() << "ms\n";
  std::cout << "Modify complete!\n\n";
  timer.reset();
  timer.start();
  for (int i = 0; i < 10000; i++) {
    vec.pop_back();
  }
  timer.stop();
  std::cout << "It costs " << timer.elapsed_ms() << "ms\n";
  std::cout << "Delete complete!\n\n";
  timer.reset();
  std::cout << "The current size of vector is " << vec.size() << "\n";
  if (vec.empty()) {
    std::cout << "Empty!\n";
  } else {
    std::cout << "Not Empty!\n";
  }
  return 0;
}