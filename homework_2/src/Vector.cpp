#include "../include/vector.h"
#include <cstring>
#include <stdexcept>
namespace custom {
template<typename T>
Vector<T>::Vector():size_(0),capacity_(4){
    data_=new T[capacity_];
}
template <typename T>
Vector<T>::~Vector(){
    delete[] data_;
}
template<typename T>
void Vector<T>::expand(){
    capacity_*=2;
    T*new_data=new T[capacity_];
    for(size_t i=0;i<=size_;i++){
        new_data[i]=data_[i];
        
    }
    
    delete[] data_;
    data_=new_data;
}
template<typename T>
void Vector<T>::push_back(const T&value){
    if (size_>=capacity_){
        expand();
    }
    data_[size_++]=value;
}
template<typename T>
void Vector<T>::pop_back(){
    if (empty()){
        throw std::runtime_error("已经为空");
    }
    size_--;
}
template<typename T>
bool Vector<T>::empty() const{
    return size_==0;
}
template<typename T>
size_t Vector<T>::size() const{
    return size_;
}
template<typename T>
T& Vector<T>::operator[](size_t index){
    return data_[index];
}
template<typename T>
const T& Vector<T>::operator[](size_t index)const{
    return data_[index];
}
template class Vector<int>;
template class Vector<double>;
template class Vector<std::string>;
}