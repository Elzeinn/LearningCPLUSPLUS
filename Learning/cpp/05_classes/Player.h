#pragma once

#include <string>

// Header: deklarasi yang bisa dilihat oleh file .cpp lain.
class Player
{
public:
    explicit Player(std::string name);
    void TakeDamage(int amount);
    [[nodiscard]] int Health() const;
    [[nodiscard]] const std::string& Name() const;

private:
    std::string name_;
    int health_{100}; // Hanya implementasi Player yang mengubahnya.
};
