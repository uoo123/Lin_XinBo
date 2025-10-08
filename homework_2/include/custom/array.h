#ifndef CUSTOM_ARRAY_H
#define CUSTOM_ARRAY_H

#include <stdexcept>

namespace custom {

template<typename T, size_t N>
class Array {
private:
    T data_[N];

public:
    Array();
    
    // 容量相关
    size_t size() const;
    
    // 元素访问
    T& operator[](size_t index);
    const T& operator[](size_t index) const;
    T& at(size_t index);
    const T& at(size_t index) const;
    
    // 迭代器支持
    T* begin();
    T* end();
    const T* begin() const;
    const T* end() const;
    
    // 赋值运算符
    Array& operator=(const Array& other);
};

} // namespace custom

// 模板实现放在头文件中
#include "array_impl.h"

#endif // CUSTOM_ARRAY_H
