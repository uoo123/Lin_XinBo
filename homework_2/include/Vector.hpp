#ifndef VECTOR_H
#define VECTOR_H

#include <cstddef>  // 包含size_t定义
#include <cstring>  // 用于内存操作

namespace custom {
template <typename T>
class Vector {
public:
    // 构造函数
    Vector() : data_(nullptr), size_(0), capacity_(0) {
        resize_capacity();
    }
    
    // 析构函数
    ~Vector() {
        delete[] data_;
        data_ = nullptr;
        size_ = 0;
        capacity_ = 0;
    }
    
    // 添加元素到末尾
    void push_back(const T& value) {
        if (size_ >= capacity_) {
            resize_capacity();
        }
        data_[size_] = value;
        size_++;
    }
    
    // 移除末尾元素
    void pop_back() {
        if (!empty()) {
            size_--;
        }
    }
    
    // 返回元素个数
    size_t size() const {
        return size_;
    }
    
    // 判断是否为空
    bool empty() const {
        return size_ == 0;
    }
    
    // 重载[]运算符
    T& operator[](size_t index) {
        return data_[index];
    }
    
    // 常量版本[]运算符
    const T& operator[](size_t index) const {
        return data_[index];
    }

private:
    T* data_;
    size_t size_;
    size_t capacity_;
    
    // 扩容函数
    void resize_capacity() {
        size_t new_capacity = (capacity_ == 0) ? 16 : capacity_ * 2;
        T* new_data = new T[new_capacity];
        
        if (data_ != nullptr && size_ > 0) {
            std::memcpy(new_data, data_, size_ * sizeof(T));
        }
        
        delete[] data_;
        data_ = new_data;
        capacity_ = new_capacity;
    }
};
} // namespace custom

#endif // VECTOR_H
    