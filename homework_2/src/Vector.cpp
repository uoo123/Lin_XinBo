#include"../include/Vector.h"

namespace custom{
    // 构造函数
template<typename T>
Vector<T>::Vector() : vector(nullptr), capacity(0), length(0) {}
// data初始化为空指针，capacity和length都为0

//析构函数
template<typename T>
Vector<T>::~Vector(){
    delete[] vector;
}

//push
template<typename T>
void Vector<T>::push_back(T new_data){
    int new_capacity;
    if(length>=capacity){//检查是否扩容
        if(capacity==0){
            new_capacity=1;
        }
        else{
            new_capacity=capacity*2;
        }
    T* new_vector=new T[new_capacity];
    for(int i=0;i<length;i++){
        new_vector[i]=vector[i];
    }
    delete [] vector;
    vector=new_vector;
    capacity=new_capacity;
    }
    
    vector[length]=new_data;
    length++;
}

//pop
template<typename T>
void Vector<T>::pop_back(){
    if(length>0){
        length--;//元素并没有删除，但用户看不到的，之后可以被覆盖
    }
}

//size
template<typename T>
int Vector<T>::size()const{
    return length;
}

//empty
template<typename T>
bool Vector<T>::empty()const{
    return length==0;//是0则真，否则为假
}
// 通过下标访问元素
template<typename T>
T& Vector<T>::operator[](int index) {
    return vector[index]; 
}

template class Vector<int>;//不懂，不加这个make不了
}