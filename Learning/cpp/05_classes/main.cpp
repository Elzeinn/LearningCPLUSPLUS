#include "Player.h"

#include <iostream>

int main()
{
    Player player{"Aether"};
    player.TakeDamage(25);
    std::cout << player.Name() << ": " << player.Health() << '\n';
    if (player.Health() != 75) return 1;
    player.TakeDamage(-10); // Input negatif tidak boleh menyembuhkan.
    if (player.Health() != 75) return 1;
    player.TakeDamage(100);
    return player.Health() == 0 ? 0 : 1;
}
