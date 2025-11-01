#ifndef ARRAY_H
#define ARRAY_H

 #include <stdexcept>
 #include <iostream>

namespace custom {

template<typename T, size_t N>
class Array {
public:
    Array();
    T& operator[](size_t index);
    const T& operator[](size_t index) const;
    T& at(size_t index);
    const T& at(size_t index) const;
    size_t size() const;
    Array& operator=(const Array& other);

    T* begin() { return data; }
    T* end() { return data + N; }
    const T* begin() const { return data; }
    const T* end() const { return data + N; }

private:
    T data[N];
};

} // namespace custom

#endif