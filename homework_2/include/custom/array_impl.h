#ifndef ARRAY_IMPL_H
#define ARRAY_IMPL_H

#include <stdexcept>
#include <algorithm>

namespace custom {

template<typename T, size_t N>
Array<T, N>::Array() {
    for (size_t i = 0; i < N; ++i) {
        data_[i] = T(); // 默认初始化为0
    }
}

template<typename T, size_t N>
size_t Array<T, N>::size() const {
    return N;
}

template<typename T, size_t N>
T& Array<T, N>::operator[](size_t index) {
    return data_[index];
}

template<typename T, size_t N>
const T& Array<T, N>::operator[](size_t index) const {
    return data_[index];
}

template<typename T, size_t N>
T& Array<T, N>::at(size_t index) {
    if (index >= N) {
        throw std::out_of_range("Index out of range!");
    }
    return data_[index];
}

template<typename T, size_t N>
const T& Array<T, N>::at(size_t index) const {
    if (index >= N) {
        throw std::out_of_range("Index out of range!");
    }
    return data_[index];
}

template<typename T, size_t N>
T* Array<T, N>::begin() {
    return data_;
}

template<typename T, size_t N>
T* Array<T, N>::end() {
    return data_ + N;
}

template<typename T, size_t N>
const T* Array<T, N>::begin() const {
    return data_;
}

template<typename T, size_t N>
const T* Array<T, N>::end() const {
    return data_ + N;
}

template<typename T, size_t N>
Array<T, N>& Array<T, N>::operator=(const Array& other) {
    if (this != &other) {
        for (size_t i = 0; i < N; ++i) {
            data_[i] = other.data_[i];
        }
    }
    return *this;
}

} // namespace custom

#endif // ARRAY_IMPL_H
