#ifndef CUSTOM_VECTOR_H
#define CUSTOM_VECTOR_H

#include <stdexcept>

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
    Vector(size_t initial_capacity);
    ~Vector();
    
    // 拷贝构造函数
    Vector(const Vector& other);
    // 赋值运算符
    Vector& operator=(const Vector& other);
    
    // 容量相关
    size_t size() const;
    bool empty() const;
    
    // 元素访问
    T& operator[](size_t index);
    const T& operator[](size_t index) const;
    
    // 修改容器
    void push_back(const T& value);
    void pop_back();
    
    // 迭代器支持（简化版）
    T* begin() { return data_; }
    T* end() { return data_ + size_; }
    const T* begin() const { return data_; }
    const T* end() const { return data_ + size_; }
};

} // namespace custom

// 模板实现放在头文件中
#include "vector_impl.h"

#endif // CUSTOM_VECTOR_H
