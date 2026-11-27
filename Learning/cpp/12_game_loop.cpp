#include <cmath>
#include <iostream>

struct Player
{
    float x{};
    float speed{4.0f}; // Unit per detik.

    void Update(float inputX, float deltaTime)
    {
        x += inputX * speed * deltaTime;
    }
};

float SimulateOneSecond(int framesPerSecond)
{
    Player player;
    const float deltaTime = 1.0f / static_cast<float>(framesPerSecond);
    for (int frame = 0; frame < framesPerSecond; ++frame)
    {
        const float inputX = 1.0f; // Simulasikan tombol kanan ditekan terus.
        player.Update(inputX, deltaTime);
        // Dalam game sungguhan, render state terbaru setelah update.
    }
    return player.x;
}

int main()
{
    const float x30 = SimulateOneSecond(30);
    const float x120 = SimulateOneSecond(120);
    std::cout << "Setelah satu detik, 30 FPS: " << x30 << ", 120 FPS: " << x120 << '\n';
    constexpr float tolerance{0.001f};
    return std::abs(x30 - 4.0f) < tolerance && std::abs(x120 - 4.0f) < tolerance ? 0 : 1;
}
