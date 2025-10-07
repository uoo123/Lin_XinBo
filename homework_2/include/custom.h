#include <iostream>
#include <memory>
#include <chrono>

#ifndef CUSTOM_H
#define CUSTOM_H

namespace custom {

    template <typename T>
    class Vector {

        private:
        
            size_t m_size;
            size_t m_capacity;
            std::unique_ptr<T[]> m_data;

            size_t min(size_t a, size_t b) {
                return a < b ? a : b;
            }

            void resize(size_t new_capacity) {
                std::unique_ptr<T[]> new_data = std::make_unique<T[]>(new_capacity);
                for (size_t i = 0; i < min(m_size, new_capacity); ++i) {
                    new_data[i] = m_data[i];
                }
                m_data = std::move(new_data);
                m_capacity = new_capacity;
            }

        public:
            Vector() {
                m_size = 0;
                m_capacity = 1;
                m_data = std::make_unique<T[]>(m_capacity);
            }
            
            Vector(const Vector& other) {
                m_size = other.m_size;
                m_capacity = other.m_capacity;
                m_data = std::make_unique<T[]>(m_capacity);
                for (size_t i = 0; i < m_size; ++i) {
                    m_data[i] = other.m_data[i];
                }
            }
            
            ~Vector() = default;

            void push_back(T& value) {
                if (m_size >= m_capacity) {
                    m_capacity = m_capacity ? m_capacity * 2 : 1;
                    resize(m_capacity);
                }
                m_data[m_size++] = value;
            }

            void push_back(T&& value) {
                if (m_size >= m_capacity) {
                    m_capacity = m_capacity ? m_capacity * 2 : 1;
                    resize(m_capacity);
                }
                m_data[m_size++] = std::move(value);
            }

            T pop_back() {
                if (m_size <= 0) {
                    throw std::out_of_range("The vector is empty");
                }
                return m_data[--m_size];
            }

            size_t size() const {
                return m_size;
            }

            bool empty() const {
                return m_size == 0;
            }

            T& operator [] (size_t index) {
                if (index >= m_size) {
                    throw std::out_of_range("The index is out of range");
                }
                return m_data[index];
            }

            const T& operator [] (size_t index) const {
                return m_data[index];
            }

            Vector& operator = (const Vector& other) {
                if (this != &other) {
                    m_size = other.m_size;
                    m_capacity = other.m_capacity;
                    m_data = std::make_unique<T[]>(m_capacity);
                    for (size_t i = 0; i < m_size; ++i) {
                        m_data[i] = other.m_data[i];
                    }
                }
                return *this;
            }

            friend std::ostream& operator << (std::ostream& os, const Vector& vec) {
                os << "Vector(";
                for (size_t i = 0; i < vec.m_size; ++i) {
                    os << vec.m_data[i];
                    if (i < vec.m_size - 1) {
                        os << ", ";
                    }
                }
                os << ")";
                return os;
            }
    };

    class Timer {
        private:
            std::chrono::time_point<std::chrono::high_resolution_clock> m_start_time;
            std::chrono::time_point<std::chrono::high_resolution_clock> m_end_time;
        
        public:
            Timer() {
                m_start_time = std::chrono::high_resolution_clock::now();
            }

            ~Timer() {
                m_end_time = std::chrono::high_resolution_clock::now();
                std::cout << "It costs " << std::chrono::duration_cast<std::chrono::nanoseconds>(m_end_time - m_start_time).count() / 1000000. << "ms" << std::endl;
            }
    };

}

#endif // CUSTOM_H