#include "../include/vector.hpp"
#include <cstring>
#include <iostream>
namespace custom {

template<typename T>
Vector<T>::Vector() : data(nullptr), capacity(0), count(0) {}

template<typename T>
Vector<T>::~Vector() {
    delete[] data;
}

template<typename T>
void Vector<T>::push_back(const T& value) {
    if (count == capacity) {
        resize();
    }
    data[count++] = value;
}

template<typename T>
void Vector<T>::pop_back() {
    if (count > 0) --count;
}

template<typename T>
T& Vector<T>::operator[](size_t index) {
    return data[index];
}

template<typename T>
const T& Vector<T>::operator[](size_t index) const {
    return data[index];
}

template<typename T>
size_t Vector<T>::size() const {
    return count;
}

template<typename T>
bool Vector<T>::empty() const {
    return count == 0;
}

template<typename T>
void Vector<T>::resize() {
    size_t new_capacity = capacity == 0 ? 1 : capacity * 2;
    T* new_data = new T[new_capacity];
    for (size_t i = 0; i < count; ++i) {
        new_data[i] = data[i];
    }
    delete[] data;
    data = new_data;
    capacity = new_capacity;
}

template class Vector<int>;

} // namespace custom