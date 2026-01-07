#include <iostream>
#include "Game/Game.h"
#include <vector>

class base
{
public:
    virtual ~base() {}
    //virtual int get() { return 5; }
};

template<typename T>
class A :public base
{
public:
    A() :m_a(10) {}
    ~A() {}
    int get() { return m_a; }

private:
    int m_a;
};

int main(int argc, char* argv[]) {

    base* b;

    A<int>* newA = new A<int>();
    b = newA;
    A<int>* a = static_cast<A<int>*>(b);
    //std::cout << b->get() << '\n';
    std::cout << a->get() << '\n';

    //A<int>* a2 = A<int>(a);



    //Game game;

    //game.Initialize();
    //game.Run();
    //game.Destroy();

    std::cout << "Hello, world!" << std::endl;
    return 0;
}
