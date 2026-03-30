#include <iostream>
#include <cstring>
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
    char *name_;  // Указатель владеет C-style строкой, на которую указывает.
    int quantity_;
    double price_;
};

void print(const containers::my_vector<Product>& v) {
    std::cout << v << std::endl;
}

}  // namespace product

template <typename T, typename... Args>
void test_my_vector(Args&&... args) {
    containers::my_vector<T> v;
    (v.push_back(std::forward<Args>(args)), ...);
    std::cout << "Size: " << v.size() << std::endl;
    std::cout << "Capacity: " << v.capacity() << std::endl;
    std::cout << "Empty: " << v.empty() << std::endl;
    std::cout << "Reserve *2" << std::endl;
    v.reserve(v.capacity() * 2);
    std::cout << "Capacity: " << v.capacity() << std::endl;
    v.resize((v.size() > 0 ?  (v.size() - 1) : 0 ));
    std::cout << "Size: " << v.size() << std::endl;
    std::cout << v << std::endl;
    std::cout << "Pop back" << std::endl;
    v.pop_back();
    std::cout << v << std::endl;
    v.clear();
    std::cout << "Clear" << std::endl;
    std::cout << v << std::endl;


}


int main() {
    /*test_my_vector<int>(5, 10);
    test_my_vector<product::Product>(product::Product("asdf", 4, 12.0), product::Product("qwe", -1, 7.5));*/

    test_my_vector<bool>(false, true, true, false, true, false, true, false, true, false);

    return 0;
}
