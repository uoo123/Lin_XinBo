#ifndef VECTOR_IMPL_H
#define VECTOR_IMPL_H

#include <algorithm>
#include <stdexcept>

namespace custom {

template<typename T>
Vector<T>::Vector() : data_(nullptr), size_(0), capacity_(0) {}

template<typename T>
Vector<T>::Vector(size_t initial_capacity) : size_(0), capacity_(initial_capacity) {
    data_ = new T[capacity_];
}

template<typename T>
Vector<T>::~Vector() {
    delete[] data_;
}

template<typename T>
Vector<T>::Vector(const Vector& other) : size_(other.size_), capacity_(other.capacity_) {
    data_ = new T[capacity_];
    for (size_t i = 0; i < size_; ++i) {
        data_[i] = other.data_[i];
    }
}

template<typename T>
Vector<T>& Vector<T>::operator=(const Vector& other) {
    if (this != &other) {
        delete[] data_;
        size_ = other.size_;
        capacity_ = other.capacity_;
        data_ = new T[capacity_];
        for (size_t i = 0; i < size_; ++i) {
            data_[i] = other.data_[i];
        }
    }
    return *this;
}

template<typename T>
size_t Vector<T>::size() const {
    return size_;
}

template<typename T>
bool Vector<T>::empty() const {
    return size_ == 0;
}

template<typename T>
T& Vector<T>::operator[](size_t index) {
    return data_[index];
}

template<typename T>
const T& Vector<T>::operator[](size_t index) const {
    return data_[index];
}

template<typename T>
void Vector<T>::resize(size_t new_capacity) {
    T* new_data = new T[new_capacity];
    for (size_t i = 0; i < size_; ++i) {
        new_data[i] = data_[i];
    }
    delete[] data_;
    data_ = new_data;
    capacity_ = new_capacity;
}

template<typename T>
void Vector<T>::push_back(const T& value) {
    if (size_ >= capacity_) {
        size_t new_capacity = (capacity_ == 0) ? 1 : capacity_ * 2;
        resize(new_capacity);
    }
    data_[size_++] = value;
}

template<typename T>
void Vector<T>::pop_back() {
    if (size_ > 0) {
        --size_;
    }
}

} // namespace custom

#endif // VECTOR_IMPL_H
