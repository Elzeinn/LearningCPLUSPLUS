#include "../Engine/Core/Application.h"
#include <raylib.h>
#include <iostream>

int main()
{
    Application app;

    app.Initialize();
    app.Run();
    app.Shutdown();

    return 0;
}
