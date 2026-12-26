#include <iostream>
class MyClass
{
public:    // Public access specifier
    int x; // Public attribute
    void Test()
    {
        this->y = 10;
        std::cout << this->y;
    }

private:   // Private access specifier
    int y; // Private attribute
};

int main()
{
    MyClass myObj;
    myObj.x = 25; // Allowed (public)
    myObj.Test();
    std::cout << "Enter";
    std::cin.get();
    return 0;
}