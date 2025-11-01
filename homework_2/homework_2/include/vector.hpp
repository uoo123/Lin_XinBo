#ifndef VECTOR_H
#define VECTOR_H
#include <cstddef> 
#include <iostream>

namespace custom {

template<typename T>
class Vector {
public:
    Vector();
    ~Vector();

    void push_back(const T& value);
    void pop_back();
    T& operator[](size_t index);
    const T& operator[](size_t index) const;
    size_t size() const;
    bool empty() const;

private:
    void resize();

    T* data;
    size_t capacity;
    size_t count;
};

} // namespace custom

#endif