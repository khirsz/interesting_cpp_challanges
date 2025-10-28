class A {
    public:
        int f1() const { return _val; };
        const int& f2() { return _val; };
        int f3() { return _val; };
    private:
        int _val;
};

void Do(const A& obj) { 
    int val = obj.f1();
    //int val = obj.f2();
    //int val = obj.f3();
    
    (void)val;
};

int main() {
    A a;
    Do(a);
    return 0;
}
