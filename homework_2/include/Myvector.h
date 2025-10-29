#include<iostream>
namespace custom
{
template<class T>
class Myvector
{
private:
    T * Vector;    //用于接受传入数据的数组
    int mycapacity;    //数组的容量
    int mysize;   //数组的大小
    public:

    Myvector();//构造函数
    ~Myvector();//析构void push_back(T& newdata);函数，用于释放创建在堆区的数据
    void push_back(T& newdata);  //插入函数
    void pop_back();  //删除函数
    int size();     //计算大小函数
    bool empty();    //判断是否为空函数
    T& operator[](int a);   //[]重载
};

}









