#include <chrono>
#include <iostream>

namespace custom
{

    template<typename T>
    class Vector
    {

    private:
        T* data_;
        size_t capacity_;
        size_t size_;

        void resize() 
        {
        size_t new_capacity = (capacity_ == 0) ? 1 : capacity_ * 2;  // 0特殊
        T* new_data = new T[new_capacity];
        if (data_ != nullptr) 
        {
            std::copy(data_, data_ + size_, new_data);
            delete[] data_;
        }
        data_ = new_data;
        capacity_ = new_capacity;
        }

    public:
        Vector() : data_(nullptr), capacity_(0), size_(0) {}
        ~Vector() {delete[] data_;}

        void push_back(T& value)
        {
            if (size_==capacity_)
            {
                resize();
            }
            data_[size_++] = value;
        }

        void pop_back()
        {
            if(size_ > 0)
            {
                size_-=1;
                // 如果元素是指针或需要清理的资源，应该在减小数量的同时释放内存
                // 但对于基本类型，感觉这样就可以了
            }
        }

        T& operator[](size_t index)
        {
            return data_[index];
        }

        size_t size() const
        {
            return this->size_;
        }

        int empty() const
        {
            int sta =(this->size() != 0) ? 0 : 1;
            // if (sta == 1)
            // {
            //     std::cout<<"Empty !";
            // }
            // else
            // {
            //     std::cout<<"Not Empty !";
            // }
            // std::cout<<std::endl;
            return sta;
        }
    };
}