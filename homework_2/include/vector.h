#ifndef CUSTOM_VECTOR_H
#define CUSTOM_VECTOR_H

#include <stdexcept>
#include <iostream>

namespace custom {

template<typename T>
class Vector {
private:
    T* data_;
    size_t size_;
    size_t capacity_;

    void resize(size_t new_capacity);

public:
    // 构造函数
    Vector();
    explicit Vector(size_t size);
    Vector(size_t size, const T& value);
    Vector(const Vector& other);
    Vector(Vector&& other) noexcept;
    
    // 析构函数
    ~Vector();

    // 赋值操作符
    Vector& operator=(const Vector& other);
    Vector& operator=(Vector&& other) noexcept;

    // 容量相关
    size_t size() const;
    size_t capacity() const;
    bool empty() const;
    void reserve(size_t new_capacity);

    // 元素访问
    T& operator[](size_t index);
    const T& operator[](size_t index) const;
    T& at(size_t index);
    const T& at(size_t index) const;

    // 修改操作
    void push_back(const T& value);
    void pop_back();
    
    // 迭代器支持（简单版本）
    T* begin() { return data_; }
    T* end() { return data_ + size_; }
    const T* begin() const { return data_; }
    const T* end() const { return data_ + size_; }
};

} // namespace custom

// 模板类定义必须在头文件中
#include "vector_impl.h"

#endif // CUSTOM_VECTOR_H