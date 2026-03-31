
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <type_traits>
#include <utility>
#include <cstring>

#include "my_vector.hpp"


namespace containers {
    template<class T, class Alloc>
    my_vector<T, Alloc>::my_vector() noexcept{
        capacity_= 0;
        size_= 0;
        array_ = nullptr;
        //array_ = reinterpret_cast<T*>(std::malloc(sizeof(T) * capacity_));
    }

    template<class T, class Alloc>
    my_vector<T, Alloc>::my_vector(std::size_t n){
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

    template<class T, class Alloc>
    my_vector<T, Alloc>::my_vector(const my_vector<T, Alloc> &other){
        std::size_t constructed = 0;
        capacity_= other.capacity_;
        size_= other.size_;
        array_ = reinterpret_cast<T*>(std::malloc(sizeof(T) * capacity_));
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

    template<class T, class Alloc>
    my_vector<T, Alloc>::my_vector(my_vector<T, Alloc> &&other) noexcept{
        array_ = other.array_;
        size_ = other.size_;
        capacity_ = other.capacity_;
        other.array_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
    }

    template<class T, class Alloc>
    my_vector<T, Alloc>& my_vector<T, Alloc>::operator=(my_vector<T, Alloc> &&other) noexcept{
        if(this == &other){
            return *this;
        }
        my_vector newVec(std::move(other));
        swap(newVec);
        return *this;
    }


    template<class T, class Alloc>
    my_vector<T, Alloc>& my_vector<T, Alloc>::operator=(const my_vector<T, Alloc> &other){
        if(this == &other){
            return *this;
        }
        my_vector newVec(other);
        swap(newVec);
        return *this;
    }

    template<class T, class Alloc>
    my_vector<T, Alloc>::~my_vector(){
        for(std::size_t i = 0; i < size_; i++){
            array_[i].~T();
        }
        std::free(array_);
    }

    template<class T, class Alloc>
    void my_vector<T, Alloc>::reserve(std::size_t n){
        if(n > capacity_){
            std::size_t constructed = 0;
            std::size_t pow = 1;
            while(n >  pow) pow <<=1;
            n = pow;
            T* newVec = reinterpret_cast<T*>(std::malloc(sizeof(T) * n));
            if (!newVec) throw std::bad_alloc();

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

    template<class T, class Alloc>
    void my_vector<T, Alloc>::push_back(T t){
        if(size_ == capacity_){
            reserve(capacity_ > 0 ? capacity_ * 2 : 1);
        }
        new (array_ + size_) T(std::move(t));
        size_++;
    }

    template<class T, class Alloc>
    void my_vector<T, Alloc>::pop_back() noexcept{
        array_[size_-1].~T();
        size_--;
    }

    template<class T, class Alloc>
    void my_vector<T, Alloc>::clear() noexcept{
        for(std::size_t i = 0; i < size_; i++){
            array_[i].~T();
        }
        size_ = 0;
    }

    template<class T, class Alloc>
    std::size_t my_vector<T, Alloc>::size() const noexcept{
        return size_;
    }

    template<class T, class Alloc>
    std::size_t my_vector<T, Alloc>::capacity() const noexcept{
        return capacity_;
    }

    template<class T, class Alloc>
    bool my_vector<T, Alloc>::empty() const noexcept{
        return size_ == 0;
    }

    template<class T, class Alloc>
    void my_vector<T, Alloc>::resize(std::size_t n){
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

    template<class T, class Alloc>
    T& my_vector<T, Alloc>::operator[](std::size_t index) noexcept{
        return array_[index];
    }

    template<class T, class Alloc>
    const T& my_vector<T, Alloc>::operator[](std::size_t index) const noexcept{
        return array_[index];
    }


    template<class T, class Alloc>
    void my_vector<T, Alloc>::swap(my_vector<T, Alloc> &other) noexcept{
        std::swap(array_, other.array_);
        std::swap(size_, other.size_);
        std::swap(capacity_, other.capacity_);
    }



    template<>
    class my_vector<bool>{
        private:
            size_t size_;
            size_t capacity_;
            char* array_;
        public:
            my_vector() noexcept{
                size_ = 0;
                capacity_ = 0;
                array_ = nullptr;
            }
            my_vector(std::size_t n){
                size_ = (n + 7) / 8;
                capacity_ = size_ + size_ % 8;
                array_ = new char[capacity_/8];
            }
            my_vector(my_vector &other){
                size_ = other.size_;
                capacity_ = other.capacity_;
                array_ = new char[capacity_];

                for(size_t i = 0; i < (size_  + 7)/ 8; i++){
                    array_[i] = other.array_[i];
                }
            }

            my_vector& operator=(my_vector &other){
                if(this == &other){
                    return *this;
                }
                my_vector newVec(other);
                swap(newVec);
                return *this;
            }

            void reserve(std::size_t n){
                if(n > capacity_){
                    char* newVec = new char[(n + 7) / 8];
                    for(size_t i = 0; i < (size_  + 7)/ 8; i ++){
                        newVec[i] = array_[i];
                    }
                    delete[] array_;
                    array_ = newVec;
                    capacity_ = n;
                }
            }

            std::size_t size() const noexcept{
                return size_;
            }

            std::size_t capacity() const noexcept{
                return capacity_;
            }

            void push_back(bool t){
                if(size_ == capacity_){
                    reserve(capacity_ == 0? 1 :  capacity_* 2);
                }
                if(t)
                    array_[size_ / 8] |= (t << (size_ % 8));
                else
                    array_[size_ / 8] &= ~(t << (size_ % 8));
                size_++;
            }

            void pop_back() noexcept{
                size_--;
            }

            void clear() noexcept{
                size_ = 0;
                capacity_ = 0;
            }

            bool operator[](std::size_t index) const noexcept{
                return (array_[index / 8] & (1 << (index % 8))) != 0;
            }

            bool empty() const noexcept{
                return size_ == 0;
            }

            void swap(my_vector &other) noexcept{
                std::swap(array_, other.array_);
                std::swap(size_, other.size_);
                std::swap(capacity_, other.capacity_);
            }

            void resize(std::size_t n){
                if(n > size_){
                    reserve(n + n % 8);
                    for(size_t i = size_; i < capacity_; i++){
                        push_back(false);
                    }
                }
                size_ = n;
            }
            ~my_vector(){
                delete[] array_;
            }
    };

    template<class T, class Alloc>
    std::ostream& operator<<(std::ostream& os, const my_vector<T, Alloc>& v){
        for(size_t i = 0; i < v.size(); i++){
            os << v[i];
            if(i != v.size() - 1)
                os << " ";
        }
        return os;
    }

}


