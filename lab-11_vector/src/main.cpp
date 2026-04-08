#include <iostream>
#include <cstring>
#include <utility>
#include<cassert>
#include "my_vector.hpp"

namespace product {
class Product {
public:
    Product(const char* name, int quantity, double price) : quantity_(quantity), price_(price) {
        name_ = new char[strlen(name) + 1];
        strcpy(name_, name);
    }

    friend std::ostream& operator<<(std::ostream& os, const Product& p){
        return os << p.name_ << " " << p.quantity_ << " " << p.price_;
    }

    Product(const Product& other) : quantity_(other.quantity_), price_(other.price_) {
        name_ = new char[strlen(other.name_) + 1];
        strcpy(name_, other.name_);
    }

    Product& operator=(const Product& other) {
        if (this == &other) {
            return *this;
        }
        delete[] name_;
        name_ = new char[strlen(other.name_) + 1];
        strcpy(name_, other.name_);
        quantity_ = other.quantity_;
        price_ = other.price_;
        return *this;
    }

    ~Product() {
        delete[] name_;
    }
private:
    char* name_;
    int quantity_;
    double price_;
};
}  // namespace product

template <typename T, typename... Args>
void test_my_vector(Args&&... args) {
    containers::my_vector<T> v;
    (v.push_back(std::forward<Args>(args)), ...);

    std::size_t newcap = (v.capacity() == 0 ? 1 : v.capacity() * 2);
    v.reserve(newcap);
    assert(v.capacity() == newcap);
    
    containers::my_vector<T> newv;
    newv = v;
    if(newv.size() > 0)
        newv.pop_back();
    assert(v.size() == newv.size() + 1);

    std::size_t old_cap = v.capacity();
    v.clear();
    assert(v.empty());
    assert(v.capacity() == old_cap);

    containers::my_vector copy_constr(newv);
    copy_constr.pop_back();
    assert(copy_constr.size() == newv.size()-1);
}

template <typename T>
void test_my_vector_default_constructible(std::size_t n) {
    containers::my_vector<T> v(n);
    assert(v.size() == n);

    std::size_t sz = n + 3;
    v.resize(sz);
    assert(v.size() == sz);

    std::size_t newsz2 = n;
    v.resize(newsz2);
    assert(v.size() == newsz2);

    v.pop_back();
    assert(v.size() == newsz2-1);

    T obj{};
    std::size_t oldsz = v.size();
    v.push_back(obj);
    assert(oldsz + 1  == v.size());
}

int main() {
    test_my_vector<int>(5, 10);
    test_my_vector<product::Product>(product::Product("asdf", 4, 12.0), product::Product("qwe", -1, 7.5));

    test_my_vector_default_constructible<int>(5);
    return 0;
}
