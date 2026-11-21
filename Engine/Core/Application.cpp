#include "Application.h"

#include "../Math/Vector3.h"
#include <chrono>
#include <iostream>
#include <thread>

void Application::Initialize()
{
    m_Running = true;

    std::cout << "Aether Engine initialized\n";
}

void Application::Run()
{
    float speed = 5.0f;
    double deltaTime = 0.016;

    std::cout << sizeof(speed) << "\n";
    std::cout << sizeof(deltaTime) << "\n";
    std::cout << sizeof(speed * deltaTime) << "\n";
}

void Application::Shutdown()
{
    std::cout << "Aether Engine shutdown\n";
}