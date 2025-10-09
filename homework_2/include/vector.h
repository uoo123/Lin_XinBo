#ifndef VECTOR_H
#define VECTOR_H
#include <cstddef>
#include <stdexcept>
namespace custom{
template <typename T>
class Vector{
public:
    Vector();
    ~Vector();
    void push_back(const T&value);
    void pop_back();
    size_t size()const;
    bool empty() const;
    T &operator[](size_t index);
    const T &operator[](size_t index)const;
private:
    T*data_;
    size_t size_;
    size_t capacity_;
    void expand();

};
}
#endif