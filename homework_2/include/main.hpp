#include<iostream>
#include<chrono>
namespace custom{
    template <typename T>
    class Vector{
        public:
        T *Data;
        int Size;
        int Capacity;
        Vector():Data(nullptr),Size(0),Capacity(4){Data=new T[Capacity];}
        ~Vector(){delete[] Data;}
        void Expend(){
            Capacity*=2;
            Refresh();}
        void Refresh(){    
            T *newData=new T[Capacity];
            if (Size>0){    
            for(int i=0;i<Size;i++){newData[i]=Data[i];}}
            if(Data!=nullptr){delete[] Data;}
            Data=newData;
        }
        void push_back(T a);
        void pop_back();
        int size();
        bool empty();
        T & operator[](int i);
    };
    class Timer{
        std::chrono::high_resolution_clock::time_point start_time;
        public:
        Timer(){start_time=std::chrono::high_resolution_clock::now();}
        ~Timer(){
            auto end_time=std::chrono::high_resolution_clock::now();
            auto duration= std::chrono::duration_cast<std::chrono::nanoseconds>(end_time-start_time);
            std::cout<<"it costs "<<duration.count()<<"ns"<<std::endl;}
    };
}