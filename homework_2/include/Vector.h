#include<iostream>
#include<chrono>
namespace custom{

template<typename T>
class Vector{
private:
    T* vector;
    int capacity;//数组容量
    int length;//实际储量
public:
    Vector();//构造函数
    ~Vector();//析构函数

    
    // 基本操作接口
    void push_back(T new_data);  // 在末尾添加元素
    void pop_back();                 // 删除末尾元素
    int size() const;             // 返回当前元素数量
    bool empty() const;              // 判断是否为空
    
    // 元素访问接口
    T& operator[](int index);             // 通过下标访问元素（可修改）
};

}

