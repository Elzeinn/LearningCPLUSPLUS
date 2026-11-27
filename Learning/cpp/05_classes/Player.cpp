#include "Player.h"

#include <utility>

Player::Player(std::string name) : name_{std::move(name)} {}

void Player::TakeDamage(int amount)
{
    if (amount <= 0) return;
    health_ = amount >= health_ ? 0 : health_ - amount;
}

int Player::Health() const { return health_; }

// Hasil dipinjam: jangan simpan melewati lifetime objek Player.
const std::string& Player::Name() const { return name_; }
