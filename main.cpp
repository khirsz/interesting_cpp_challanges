#include <iostream>

class A {
    public:
    virtual ~A() { std::cout << "A\n"; }
};

class B : public A {
    public:
    ~B() { std::cout << "B\n"; }
};

int main() {
    A* ptr = new B();
    delete ptr;

    std::cout << "end\n";
}