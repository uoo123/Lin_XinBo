#include "../include/main.hpp"
#include<iostream>
namespace custom{
template <typename T>
void Vector<T>::push_back(T a){if (Capacity<=Size){Expend();}
Data[Size]=a;
Size++;};
template <typename T>
void Vector<T>::pop_back(){if (Size>0) Size--;}
template <typename T>
int Vector<T>::size(){return Size;};
template <typename T>
bool Vector<T>::empty(){return Size==0;};
template <typename T>
T& Vector<T>::operator[](int i){return Data[i];};
template class Vector<int>;}