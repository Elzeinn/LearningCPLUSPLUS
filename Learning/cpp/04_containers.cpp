#include <array>
#include <iostream>
#include <map>
#include <string>
#include <vector>

int main()
{
    const std::array<int, 4> blockIds{1, 1, 2, 3}; // Ukuran tetap.
    int sum{};
    for (int id : blockIds) sum += id; // Range-based for.
    std::cout << "Total ID: " << sum << '\n';

    std::vector<std::string> hotbar{"wood", "stone"}; // Ukuran dinamis.
    hotbar.push_back("food");
    std::cout << "Slot 0: " << hotbar.at(0) << '\n'; // at() memeriksa batas.

    std::map<std::string, int> inventory{{"wood", 3}}; // Key -> value.
    ++inventory["wood"];
    ++inventory["stone"]; // operator[] membuat nilai 0 jika key belum ada.
    for (const auto& [item, count] : inventory)
    {
        std::cout << item << ": " << count << '\n';
    }
    std::cout << "Punya food? " << std::boolalpha << inventory.contains("food") << '\n';
}
