#pragma once
#include <string>
#include <variant>
#include <unordered_map>
#include <vector>
#include <optional>
// Inventory.h

enum class InventoryResult
{
    Success,
    InvalidItem,
    InvalidCount,
    NotEnoughWeight,
    NotEnoughSlots,
    NotEnoughItem,
    InvalidSlot,
};

using MetadataValue = std::variant<int, float, std::string, bool>;
using Metadata = std::unordered_map<std::string, MetadataValue>;
struct InventoryItem
{
    std::string item;
    int count = 0;

    Metadata metadata;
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
InventoryResult AddItem(Player &player, const std::string &item, int count, const Metadata &metadata = {});
InventoryResult RemoveItem(Player &player, const std::string &item, int count, const std::optional<Metadata> &metadata = std::nullopt);
void ShowInventory(const Player &player);
bool SetMaxWeight(Player &player, int maxWeight);
int GetItemCount(const Player &player, const std::string &item, const std::optional<Metadata> &metadata = std::nullopt);

InventoryResult CanCarryItem(const Player &player, const std::string &item, int count, const Metadata &metadata = {});
InventoryResult MoveSlot(Player &player, int fromSlot, int toSlot);
ItemSearchResult SearchItem(const Player &player, const std::string &item, const std::optional<Metadata> &metadata = std::nullopt);
std::string GetInventoryErrorMessage(InventoryResult result);
std::string FormatMetadata(const Metadata &metadata);
std::optional<Metadata> GetMetadata(const Player &player, int slot);
InventoryResult SetMetadata(Player &player, int slot, const Metadata &metadata);
std::int64_t CalculateWeight(const Player &player);
InventoryResult RemoveItemFromSlot(Player &player, int slot, int count);
InventoryResult SetDurability(Player &player, int slot, int durability);