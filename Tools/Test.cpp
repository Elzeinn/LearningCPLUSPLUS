#include <iostream>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <iomanip>
#include <span>
#include <string>
struct Example
{
    double d;
    int b;
    char a;
    char c;
};

struct ExamplePadded
{
    char a;
    int b;
    char c;
    double d;
};

struct Player
{
    int health;
    int armour;
    std::string name;
};

std::size_t AddressOffset(const void *base, const void *field)
{
    return static_cast<std::size_t>(
        static_cast<const char *>(field) - static_cast<const char *>(base));
}

int main()
{

    Player player = {
        100,
        50,
        "Elzein",
    };

    std::cout << "Size  Player    = " << sizeof(player) << "\n";
    std::cout << "Alignment Player = " << alignof(Player) << "\n";

    std::cout << "Base    Player  = " << &player << "\n";

    std::cout << "\n-- Player field offsets --\n";
    std::cout << "health: delta = " << AddressOffset(&player, &player.health)
              << " | addr = " << static_cast<const void *>(&player.health) << "\n";
    std::cout << "armour: delta = " << AddressOffset(&player, &player.armour)
              << " | addr = " << static_cast<const void *>(&player.armour) << "\n";
    std::cout << "name:   delta = " << AddressOffset(&player, &player.name)
              << " | addr = " << static_cast<const void *>(&player.name) << "\n";

    auto bytesPlayer = std::as_bytes(std::span{&player, 1});

    for (std::size_t i = 0; i < bytesPlayer.size(); i++)
    {
        std::cout
            << "Offset " << std::dec << i
            << " | Address "
            << static_cast<const void *>(&bytesPlayer[i])
            << " | ";

        std::cout
            << "0x"
            << std::hex
            << std::uppercase
            << std::setw(2)
            << std::setfill('0')
            << std::to_integer<unsigned int>(bytesPlayer[i])
            << "\n";
    }

    system("pause");
    return 0;
}