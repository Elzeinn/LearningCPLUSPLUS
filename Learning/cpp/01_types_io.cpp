#include <iostream>
#include <sstream>
#include <string>

int main(int argc, char* argv[])
{
    const std::string playerName{"Aether"}; // const: nilainya tak bisa diubah.
    constexpr int maxHealth{100};           // Diketahui saat compile.
    int health{75};                         // Kurung kurawal menginisialisasi nilai.
    const bool alive{health > 0};
    const char rank{'A'};                    // Satu karakter, bukan string.
    const float percent = static_cast<float>(health) / maxHealth * 100.0f;
    std::cout << playerName << " rank " << rank << ": " << percent
              << "% | alive=" << std::boolalpha << alive << '\n';

    // Default memakai teks tetap supaya test tidak menunggu keyboard.
    std::istringstream exampleInput{"20"};
    const bool interactive = argc > 1 && std::string{argv[1]} == "--interactive";
    std::istream& input = interactive ? std::cin : exampleInput;
    int damage{};
    if (interactive) std::cout << "Damage (0-100): ";
    if (!(input >> damage) || damage < 0 || damage > maxHealth)
    {
        std::cerr << "Damage harus angka antara 0 dan 100.\n";
        return 1;
    }
    health -= damage;
    if (health < 0) health = 0;
    std::cout << "Health: " << health << '\n'; // Input default: 55.
}
