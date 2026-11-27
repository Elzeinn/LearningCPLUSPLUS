#pragma once
#include <string>
#include <variant>
#include <unordered_map>
#include <vector>
// Inventory.h

enum class InventoryResult
{
    Success,
    InvalidItem,
    InvalidCount,
    NotEnoughWeight,
    NotEnoughSlots,
    NotEnoughItem,
};

using MetadataValue = std::variant<int, float, std::string, bool>;
struct InventoryItem
{
    std::string item;
    int count = 0;

    std::unordered_map<std::string, MetadataValue> metadata;
};

struct Item
{
    std::string name;
    std::string label;
    std::string description;
    bool stack = false;
    int weight = 0;
};

struct Player
{
    std::string name;
    std::unordered_map<int, InventoryItem> inventory;
    int maxSlot = 10;
    int weight = 0;
    int maxWeight = 5000;
};

struct ItemSearchResult
{
    std::vector<int> slots;
    int totalCount = 0;
};

inline std::unordered_map<std::string, Item> items = {
    {"burger", {.name = "burger", .label = "Burger", .description = "Makanan", .stack = true, .weight = 4000}},
    {"water", {.name = "water", .label = "Water", .description = "Minuman", .weight = 2000}}};
int GetEmptySlot(const Player &player);
InventoryResult AddItem(Player &player, const std::string &item, int count);
InventoryResult RemoveItem(Player &player, const std::string &item, int count);
void ShowInventory(const Player &player);
bool SetMaxWeight(Player &player, int maxWeight);
int GetItemCount(const Player &player, const std::string &item);

InventoryResult CanCarryItem(const Player &player, const std::string &item, int count);

ItemSearchResult SearchItem(const Player &player, const std::string &item);
std::string GetInventoryErrorMessage(InventoryResult result);