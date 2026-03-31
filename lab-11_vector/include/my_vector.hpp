#define LAB_VECTOR_MOVE_AWARE 1
#define LAB_VECTOR_EXCEPTIONS 1
#ifndef MY_VECTOR_H_
#define MY_VECTOR_H_


#include <cstddef>
#include <memory>
#include <ostream>

namespace containers {
template<class T, class Alloc>
class my_vector;

template<class T, class Alloc>
std::ostream& operator<<(std::ostream& os, const my_vector<T, Alloc>& v);

template<class T, class Alloc  = std::allocator<T>>
class my_vector {
public:
    my_vector() noexcept;
    my_vector(std::size_t n);
    my_vector(const my_vector &other);
    my_vector(my_vector &&other) noexcept;
    my_vector& operator=(const my_vector &other);
    my_vector& operator=(my_vector &&other) noexcept;
    my_vector(my_vector &&other);
    ~my_vector();

    std::size_t size() const noexcept;
    std::size_t capacity() const noexcept;
    bool empty() const noexcept;

    void resize(std::size_t n);
    void reserve(std::size_t n);

    T& operator[](std::size_t index) noexcept;
    const T& operator[](std::size_t index) const noexcept;

    void push_back(T t);
    void pop_back() noexcept;
    void clear() noexcept;
    void swap(my_vector &other) noexcept;

    friend std::ostream& operator<<(std::ostream& os, const my_vector& v);


private:
    std::size_t capacity_;
    std::size_t size_;
    T* array_;
    Alloc allocator;
};


}
#include "my_vector_impl.hpp"


#endif  // MY_VECTOR_H_
