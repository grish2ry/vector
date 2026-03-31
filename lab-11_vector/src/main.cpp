#include <iostream>
#include <cstring>
#include <utility>
#include "my_vector.hpp"

namespace defaultConstructibleObj{
class Obj{
    private:
        static int id;
        int lockal_id;
    public:
    Obj(){
        id++;
        lockal_id = id;
    }
    friend std::ostream& operator<<(std::ostream& os, const Obj& o){
        os << o.lockal_id << " ";
        return os;
    }
};

int defaultConstructibleObj::Obj::id = 0;
}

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

    std::cout << "Vector: " << v << std::endl;
    std::cout << "size = " << v.size() << ", capacity = " << v.capacity() << std::endl;

    if (!v.empty()) {
        std::cout << "First element: " << v[0] << std::endl;
    }
    std::size_t newcap = (v.capacity() == 0 ? 1 : v.capacity() * 2);
    v.reserve(newcap);
    std::cout << "Reserve: capacity = " << v.capacity() << std::endl;
    
    containers::my_vector<T> newv;
    newv = v;
    if(newv.size() > 0)
        newv.pop_back();
    std::cout << "Copy + pop_back: " << newv << std::endl;
    std::cout << "Orig: " << v << std::endl;
    if (!v.empty()) {
        v.pop_back();
        std::cout << "Pop_back: " << v << std::endl;
    }
    v.clear();
    std::cout << "Empty(clear) = " << v.empty() << ", size = " << v.size() << std::endl;
    std::cout << std::endl;
}

template <typename T>
void test_my_vector_default_constructible(std::size_t n) {
    containers::my_vector<T> v(n);
    std::cout << "n = " << n << ": " << v << std::endl;
    std::cout << "size = " << v.size() << ", capacity = " << v.capacity() << std::endl;

    std::size_t newsz = n + 3;
    v.resize(newsz);
    std::cout << "Resize: " << v << std::endl;
    std::cout << "size = " << v.size() << ", capacity = " << v.capacity() << std::endl;

    std::size_t newsz2 = (n > 0 ? n - 1 : 0);
    v.resize(newsz2);
    std::cout << "Resize: " << v << std::endl;
    std::cout << "size = " << v.size() << ", capacity = " << v.capacity() << std::endl;

    v.pop_back();
    std::cout << "Pop_back: " << v << std::endl;
    std::cout << "size = " << v.size() << ", capacity = " << v.capacity() << std::endl;
    std::cout << std::endl;
}

int main() {
    test_my_vector<int>(5, 10);
    test_my_vector<product::Product>(product::Product("asdf", 4, 12.0), product::Product("qwe", -1, 7.5));

    test_my_vector_default_constructible<int>(5);
    test_my_vector_default_constructible<defaultConstructibleObj::Obj>(10);
    return 0;
}

