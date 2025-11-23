#include <iostream>
#include <stdexcept>

class uniquePtr{
    int* ptr = nullptr;

public:
    uniquePtr(int* p = nullptr): ptr(p) {}
    uniquePtr(int value = 0) : ptr(new int(value)) {}    
   
    ~uniquePtr() {
        delete ptr;
    }

    uniquePtr(const uniquePtr&) = delete;
    uniquePtr& operator = (const uniquePtr&) = delete;
    uniquePtr(const uniquePtr&&) = delete;
    uniquePtr& operator = (const uniquePtr&&) = delete;

    bool isValid() const {
       return ptr != nullptr;
    }

    operator bool() const {
        return ptr != nullptr;
    } 

    int& operator*() const{
        if (!ptr) {
            throw std::runtime_error("Dereferencing null uniquePtr");
        }
        return *ptr;
    } 
    
    int* operator->() const{
        if (!ptr) {
            throw std::runtime_error("Accessing null uniquePtr");
        }
        return ptr;
    }

    int* get() const{
        return ptr;
    }

    void reset(int* p = nullptr) {
        if(ptr != p){
            delete ptr;
        }        
        ptr = p;
    }
};

int main() {
    uniquePtr p(new int(10));

    if(p.isValid()) {
        std::cout << "Вказівник дійсний." << *p << std::endl;
    }

    if (p) {
        std::cout << "Значення: " << *p << std::endl;
    }
    
    p.reset(new int(42));
    std::cout << "Після reset: " << *p << std::endl;
    p.reset();

    if(!p){
        std::cout << "Вказівник тепер недійсний." << std::endl;
    }

    return 0;
}