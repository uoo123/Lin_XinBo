#include <stdexcept>

namespace custom
{
    /************************模拟Vector**************************/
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
            return sta;
        }
    };

    /************************模拟Array**************************/
    template<typename S,size_t N>
    class Array
    {
    private:
        S arr_data[N];

    public:
        Array()
        {
            for(size_t i = 0; i < N ; ++i)
            {
                arr_data[i] = S();  // 应该是默认初始值为0
            }
        }

        constexpr size_t size() const noexcept 
        {
        return N;
        }

        S& at(size_t index)
        {
            if(index >= N)
            {
                throw std::out_of_range("Index out of range!");
            }
            else return arr_data[index];
        }

        S& operator[](size_t target)
        {
            return arr_data[target];
        }

        Array& operator=(Array& other)
        {
            if (this != &other) 
            {
                for (size_t i = 0; i < N; ++i) 
                {
                    arr_data[i] = other.arr_data[i];
                }
            }
            return *this;           
        }

        S* begin() noexcept 
        {
            return arr_data;
        }

        S* end() noexcept 
        {
            return arr_data + N;
        }
    };   
}