// #include "myVector.hpp"
// using namespace custom;

// template <typename T> Vector<T>::Vector()
// {
//     this->pdata = new T[64];
//     this->data_size = 0;
//     this->using_size = 0;
// }

// template <typename T> Vector<T>::Vector(size_t size)
// {
//     this->pdata = new T[size];
//     this->data_size = size;
//     this->using_size = 0;
// }

// template <typename T> Vector<T>::Vector(const Vector& copy)
// {

//     this->pdata = new T[copy.data_size];
//     if (this->pdata != nullptr)
//     {
//         this->data_size = copy.data_size;
//         this->using_size = copy.using_size;
//         for (size_t i = 0; i < copy.using_size; i++)
//         {
//             this->pdata[i] = copy.pdata[i];
//         }
//     }
//     else
//     {
//         this->data_size = 0;
//         this->using_size = 0;
//     }
// }

// template <typename T> Vector<T>::~Vector()
// {
//     if (this->pdata != nullptr)
//     {
//         delete[] this->pdata;
//         this->pdata = nullptr;
//     }
// }

// template <typename T> size_t Vector<T>::size()
// {
//     return this->using_size;
// }

// template <typename T> size_t Vector<T>::capacity() const
// {
//     return this->data_size;
// }

// template <typename T> void Vector<T>::push_back(T newdata)
// {
//     if (this->using_size == this->data_size)
//     {
//         T* temp;
//         size_t newsize = this->data_size == 0 ? 1 : 2 * this->data_size;
//         this->data_size = newsize;
//         temp = new T[newsize];
//         for (size_t i = 0; i < this->using_size; i++)
//         {
//             temp[i] = this->pdata[i];
//         }
//         delete[] this->pdata;
//         this->pdata = temp;
//     }
//     this->pdata[this->using_size] = newdata;
//     this->using_size++;
// }

// template <typename T> void Vector<T>::push_back(T* newdata, size_t len)
// {
//     if (newdata == nullptr || len == 0)
//     {
//         return;
//     }
//     if (this->using_size + len > this->data_size)
//     {
//         T* temp;
//         size_t newsize = len > this->data_size ? this->data_size + 2 * len : this->data_size * 2;
//         temp = new T[newsize];
//         for (size_t i = 0; i < this->using_size; i++)
//         {
//             temp[i] = this->pdata[i];
//         }
//         delete[] this->pdata;
//         this->pdata = temp;
//         this->data_size = newsize;
//     }
//     for (size_t i = 0; i < len; i++)
//     {
//         this->pdata[this->using_size + i] = newdata[i];
//     }
//     this->using_size += len;
// }

// template <typename T> void Vector<T>::pop_back()
// {

//     if (this->using_size)
//     {
//         this->using_size--;
//     }
// }

// template <typename T> bool Vector<T>::empty()
// {
//     if (this->using_size == 0)
//     {
//         return true;
//     }
//     else
//     {
//         return false;
//     }
// }

// template <typename T> T& Vector<T>::operator[](size_t index)
// {
//     return this->pdata[index];
// }

// template <typename T> Vector<T>& Vector<T>::operator=(const Vector& vec)
// {
//     if (this != &vec)
//     {
//         this->data_size = vec.data_size;
//         this->using_size = vec.using_size;
//         T* temp = new T[this->data_size];
//         delete[] this->pdata;
//         this->pdata = temp;
//         for (size_t i = 0; i < this->using_size; i++)
//         {
//             this->pdata[i] = vec.pdata[i];
//         }
//     }
//     return *this;
// }

// template <typename T> T& Vector<T>::at(size_t index)
// {
//     if (index >= this->using_size)
//     {
//         throw std::out_of_range("Index out of range");
//     }
//     else
//     {
//         return this->pdata[index];
//     }
// }
