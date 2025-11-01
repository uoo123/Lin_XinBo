#include "../include/array.hpp"
#include <cstddef> 
#include <iostream>
namespace custom {

template<typename T, size_t N>
Array<T, N>::Array() {
    for (size_t i = 0; i < N; ++i) {
        data[i] = T{};
    }
}

template<typename T, size_t N>
T& Array<T, N>::operator[](size_t index) {
    return data[index];
}

template<typename T, size_t N>
const T& Array<T, N>::operator[](size_t index) const {
    return data[index];
}

template<typename T, size_t N>
T& Array<T, N>::at(size_t index) {
    if (index >= N) throw std::out_of_range("Index out of range!");
    return data[index];
}

template<typename T, size_t N>
const T& Array<T, N>::at(size_t index) const {
    if (index >= N) throw std::out_of_range("Index out of range!");
    return data[index];
}

template<typename T, size_t N>
size_t Array<T, N>::size() const {
    return N;
}

template<typename T, size_t N>
Array<T, N>& Array<T, N>::operator=(const Array<T, N>& other) {
    for (size_t i = 0; i < N; ++i) {
        data[i] = other.data[i];
    }
    return *this;
}

// 显式实例化
template class Array<int, 10000>;

} // namespace custom