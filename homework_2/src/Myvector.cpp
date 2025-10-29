#include"../include/Myvector.h"    //..是会退到homework文件夹再指定到头文件
namespace custom{

    template<typename T>
    //构造函数
    Myvector<T>::Myvector():Vector(nullptr),mycapacity(0),mysize(0)
    {
          //把容器初始化
    }
   
    template<typename T>
    //析构函数
    Myvector<T>::~Myvector()
    {
        delete[] Vector;   //把new出来的数据内存释放掉
    }
    template<typename T>
    //插入函数
    void Myvector<T>::push_back(T& newdata)
    {
            
        if(Myvector<T>::mysize == Myvector<T>::mycapacity)   //先判断一些容量是否满了
        {
            int newmycapacity;
            if(Myvector<T>::mycapacity != 0)   //如果初始容量不为0
            {
                 newmycapacity = Myvector<T>::mycapacity*2;
            }
            else 
            {
                 newmycapacity = 1;  //如果初始容量为0,则先把其赋成1
            }
            
          
            T* newVector = new T[newmycapacity];   //创建一个新的数组（两倍原来的容量）
            
            //接下来把原来数组中的数据转移到新的数组中
            for(int i = 0;i< Myvector<T>::mysize;i++)
            {
                newVector[i] = Myvector<T>::Vector[i];
            }
            //再释放掉原来的数组
            delete[] Myvector<T>::Vector;
            //再把新的数组赋值回去
            Myvector<T>::Vector = newVector;
            //再把容量改成新的两倍容量
            Myvector<T>::mycapacity = newmycapacity;
        }
        //把当前大小的下一个位置插上传入的数据
        Myvector<T>::Vector[Myvector<T>::mysize++] = newdata;
    }
    template<typename T>
    //普通类型删除函数
    void Myvector<T>::pop_back()
    {
        if(Myvector<T>::mysize > 0)  //先判断容器是否为空
        {
            Myvector<T>::mysize -=1;   //即把大小减一，即删除最后一个数据
        }
    }
    
    //指针类型删除函数（模板特化）
    
    template<typename T>
    //计算大小函数
    int Myvector<T>::size()
    {
        return Myvector<T>::mysize;
    }
    template<typename T>
    //判断是否为空函数
    bool Myvector<T>::empty()
    {
       if(Myvector<T>::mysize == 0)
       {
        return 1;
       }
       else {
       {
        return 0;
       }
       }
    }
    template<typename T>
    //[]重载函数
    T& Myvector<T>::operator[](int a)
    {
        return Myvector<T>::Vector[a]; 
    }
    
}





