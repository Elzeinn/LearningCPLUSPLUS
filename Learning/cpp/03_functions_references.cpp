#include <iostream>
#include <string>

struct Player
{
    std::string name;
    int health;
};

int PreviewDamage(int health, int amount) // Salinan: pemanggil tidak berubah.
{
    return amount >= health ? 0 : health - amount;
}

void ApplyDamage(Player& player, int amount) // Reference: objek asli.
{
    if (amount <= 0) return;
    player.health = PreviewDamage(player.health, amount);
}

void Print(const Player& player) // Tidak menyalin dan tidak bisa mengubah player.
{
    std::cout << player.name << ": " << player.health << '\n';
}

int main()
{
    Player player{"Aether", 100};
    std::cout << "Preview: " << PreviewDamage(player.health, 30) << '\n';
    Print(player); // Masih 100.
    ApplyDamage(player, 30);
    Print(player); // Sekarang 70.
    return player.health == 70 ? 0 : 1;
}
