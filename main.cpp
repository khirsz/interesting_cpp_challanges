#include <iostream>
#include <vector>

template <class Derived, class Base>
struct Clonable : Base { //CRTP
    virtual Base* do_clone() {
        return new Derived(*static_cast<Derived*>(this));
    }
    Derived* clone() { // not virtual
        return static_cast<Derived*>(do_clone());
    }

    using Base::Base;
};

struct empty {};

struct Base : public Clonable<Base, empty>
{
    Base() : a(-1) { }
    Base(int i) : a (i) {}
    int a;
    
    virtual bool equals (Base* other) const { return other->a == this->a; }
};

struct Derived1 : public Clonable<Derived1, Base>
{
    Derived1(int i) : b(i) {}

    int b;

    virtual bool equals (Base* other) const override
    {
      if (Derived1* ptr = dynamic_cast<Derived1*>(other); ptr != nullptr)
        return ptr->b == this->b && Base::equals(other);
      return false;
    }
};

struct Derived2 : public Clonable<Derived2, Base>
{
    Derived2(int i) : c(i) {}
    int c;

    virtual bool equals (Base* other) const override
    {
      if (Derived2* ptr = dynamic_cast<Derived2*>(other); ptr != nullptr)
        return ptr->c == this->c && Base::equals(other);
      return false;
    }
};                                                                                                                                                                           

std::vector<Base*> deep_copy(std::vector<Base*> original)
{   
    std::vector<Base*> tmp{};
    for(auto ptr : original) {
        tmp.push_back(ptr->clone());
    }
    return tmp;
}

int main()
{
    std::vector<Base*> vec;
    vec.push_back(new Base(2));
    vec.push_back(new Derived1(5));
    vec.push_back(new Derived2(7));
    vec[1]->a = 3;

    std::vector<Base*> vec2 = deep_copy(vec);

    if (vec.size() != vec2.size())
    {
        std::cout << "false size" << std::endl;
    }
    else
    {
      for(size_t i = 0; i < vec.size(); ++i)
      {
          if (vec[i] == vec2[i] || !vec[i]->equals(vec2[i]))
              std::cout << "false at " << i << std::endl;
      }
    }
    
    return 0;
}