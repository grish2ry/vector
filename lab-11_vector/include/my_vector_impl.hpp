
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <type_traits>
#include <utility>
#include <cstring>

#include "my_vector.hpp"

namespace containers {
    template<class T>
    my_vector<T>::my_vector() noexcept{
        capacity_= 0;
        size_= 0;
        array_ = nullptr;
    }

    template<class T>
    my_vector<T>::my_vector(std::size_t n){
        std::size_t pow = 1;
        while(n >  pow) pow <<=1;
        capacity_= pow;

        size_= n;
        //array = allocator.allocate(n)
        array_ = reinterpret_cast<T*>(std::malloc(sizeof(T) * capacity_));
        if (!array_) throw std::bad_alloc();

        if constexpr (std::is_default_constructible_v<T>) {
            std::size_t constructed = 0;
            try{
                for(std::size_t i = 0; i < size_; i++){
                    new (array_ + i) T();
                    constructed++;
                }
            }
            catch(...){
                for(std::size_t i = 0; i < constructed; i++){
                    array_[i].~T();
                }
                std::free(array_);
                throw;
            }
        }
    }

    template<class T>
    my_vector<T>::my_vector(const my_vector<T> &other){
        capacity_= other.capacity_;
        size_= other.size_;

        array_ = reinterpret_cast<T*>(std::malloc(sizeof(T) * capacity_));
        std::size_t constructed = 0;

        if (!array_) throw std::bad_alloc();
        try{
            for(std::size_t t = 0; t < size_; t++){
                //allocator.construct(array_ + t, other.array_[t]);
                new (array_ + t) T(other.array_[t]);
                constructed++;
            }
        }
        catch(...){
            for(std::size_t i = 0; i < constructed; i++){
                array_[i].~T();
            }
            std::free(array_);
            throw;
        }
    }

    template<class T>
    my_vector<T>::my_vector(my_vector<T> &&other) noexcept{
        array_ = other.array_;
        size_ = other.size_;
        capacity_ = other.capacity_;
        other.array_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
    }

    template<class T>
    my_vector<T>& my_vector<T>::operator=(my_vector<T> &&other) noexcept{
        if(this == &other){
            return *this;
        }
        my_vector newVec(std::move(other));
        swap(newVec);
        return *this;
    }

    template<class T>
    my_vector<T>& my_vector<T>::operator=(const my_vector<T> &other){
        if(this == &other){
            return *this;
        }
        my_vector newVec(other);
        swap(newVec);
        return *this;
    }

    template<class T>
    my_vector<T>::~my_vector(){
        for(std::size_t i = 0; i < size_; i++){
            array_[i].~T();
        }
        std::free(array_);
    }

    template<class T>
    void my_vector<T>::reserve(std::size_t n){
        if(n > capacity_){
            std::size_t pow = 1;
            while(n >  pow) pow <<=1;
            n = pow;

            T* newVec = reinterpret_cast<T*>(std::malloc(sizeof(T) * n));
            if (!newVec) throw std::bad_alloc();
            std::size_t constructed = 0;
            try{
                for (std::size_t i = 0; i < size_; i++) {
                    new (newVec + i) T(std::move(array_[i]));
                    constructed++;
                }
            }
            catch(...){
                for (std::size_t i = 0; i < constructed; i++) {
                    newVec[i].~T();
                }
                std::free(newVec);
                throw;
            }

            for (std::size_t i = 0; i < size_; i++) {
                array_[i].~T();
            }
            std::free(array_);
            array_ = newVec;
            capacity_ = n;
        }
    }

    template<class T>
    void my_vector<T>::push_back(const T& t){
        if(size_ == capacity_){
            reserve(capacity_ > 0 ? capacity_ * 2 : 1);
        }
        new (array_ + size_) T(std::move(t));
        size_++;
    }

    template<class T>
    void my_vector<T>::pop_back() noexcept{
        array_[size_-1].~T();
        size_--;
    }

    template<class T>
    void my_vector<T>::clear() noexcept{
        for(std::size_t i = 0; i < size_; i++){
            array_[i].~T();
        }
        size_ = 0;
    }

    template<class T>
    std::size_t my_vector<T>::size() const noexcept{
        return size_;
    }

    template<class T>
    std::size_t my_vector<T>::capacity() const noexcept{
        return capacity_;
    }

    template<class T>
    bool my_vector<T>::empty() const noexcept{
        return size_ == 0;
    }

    template<class T>
    void my_vector<T>::resize(std::size_t n){
        if(n > size_){
            std::size_t constructed = 0;
            reserve(n);
            if constexpr (std::is_default_constructible_v<T>) {
                try{
                    for(std::size_t i = size_; i < n; i++){
                        new (array_ + i) T();
                        constructed++;
                    }
                }
                catch(...){
                    for(std::size_t i = size_; i < size_ + constructed; i++){
                        array_[i].~T();
                    }
                    throw;
                }
            }
        }
        else{
            for(std::size_t i = n; i < size_; i++){
                array_[i].~T();
            }
        }
        size_ = n;
    }

    template<class T>
    T& my_vector<T>::operator[](std::size_t index) noexcept{
        return array_[index];
    }

    template<class T>
    const T& my_vector<T>::operator[](std::size_t index) const noexcept{
        return array_[index];
    }

    template<class T>
    void my_vector<T>::swap(my_vector<T> &other) noexcept{
        std::swap(array_, other.array_);
        std::swap(size_, other.size_);
        std::swap(capacity_, other.capacity_);
    }

    template<class T>
    std::ostream& operator<<(std::ostream& os, const my_vector<T>& v){
        for(size_t i = 0; i < v.size(); i++){
            os << v[i];
            if(i != v.size() - 1)
                os << " ";
        }
        return os;
    }
}
