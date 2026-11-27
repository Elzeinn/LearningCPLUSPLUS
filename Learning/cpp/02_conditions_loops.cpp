#include <iostream>

enum class Block { Air, Grass, Dirt, Stone }; // Pilihan bernama dan bertipe.

const char* BlockName(Block block)
{
    switch (block)
    {
        case Block::Air: return "air";
        case Block::Grass: return "grass";
        case Block::Dirt: return "dirt";
        case Block::Stone: return "stone";
    }
    return "unknown";
}

int main()
{
    for (int y = 3; y >= 0; --y)
    {
        Block block = Block::Air;
        if (y == 2) block = Block::Grass;
        else if (y == 1) block = Block::Dirt;
        else if (y == 0) block = Block::Stone;
        if (block == Block::Air) continue; // Lewati iterasi ini.
        std::cout << y << ": " << BlockName(block) << '\n';
    }

    int attempts{3};
    while (attempts > 0)
    {
        --attempts;
        if (attempts == 1) break; // Hentikan loop ini sebelum iterasi berikutnya.
    }
    std::cout << "Sisa percobaan: " << attempts << '\n';
}
