#include "../Engine/Core/Application.h"
#include <iostream>

int main()
{
    Application app;

    app.Initialize();
    app.Run();
    app.Shutdown();
    std::cout << "\nPress Enter to exit...";
    std::cin.get();
    return 0;
}