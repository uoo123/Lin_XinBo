#ifndef __VECTOR_HPP
#define __VECTOR_HPP

#include <iostream>

namespace custom{
    template <typename T>
    class Vector{
        private:
            T* start;
            T* finish;
            T* end_of_storage;
            
            void reallocate(size_t new_capacity) {
                T* new_start = new T[new_capacity];
                size_t current_size = size();
                for(size_t i = 0; i < current_size; ++i) {
                    new_start[i] = start[i];
                }
                delete[] start;
                start = new_start;
                finish = start + current_size;
                end_of_storage = start + new_capacity;
            }
            
        public:
            Vector() : start(nullptr), finish(nullptr), end_of_storage(nullptr) {
                reallocate(4);
            }
            
            ~Vector(){
                delete[] start;
                start = nullptr;
                finish = nullptr;
                end_of_storage = nullptr;
            }
            
            size_t capacity() const {
                return (end_of_storage - start);
            }

            void push_back(const T& val){
                if(finish == end_of_storage) {
                    size_t new_capacity = capacity() == 0 ? 4 : capacity() * 2;
                    reallocate(new_capacity);
                }
                
                *finish = val;
                ++finish;
            }

            void pop_back(){
                if(finish > start) {
                    --finish;
                }
            }

            size_t size() const {
                return (finish - start);
            }            

            bool empty() const {
                return (start == finish);
            }

            T& operator[](size_t n){
                return *(start + n);
            }
    };
}

#endif 
