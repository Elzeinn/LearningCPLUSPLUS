#include "Inventory.h"
#include <iostream>
#include <iomanip>
#include <cassert>
#include <cstdint>

// Inventory.cpp
std::string GetInventoryErrorMessage(InventoryResult result)
{
    switch (result)
    {
    case InventoryResult::Success:
        return "Berhasil";
    case InventoryResult::InvalidItem:
        return "Item tidak ditemukan";
    case InventoryResult::InvalidCount:
        return "Jumlah item tidak valid";
    case InventoryResult::NotEnoughWeight:
        return "Kapasitas berat tidak mencukupi";
    case InventoryResult::NotEnoughSlots:
        return "Slot inventaris penuh";
    case InventoryResult::NotEnoughItem:
        return "Jumlah item tidak mencukupi";
    default:
        return "Terjadi kesalahan yang tidak diketahui";
    }
}
int GetEmptySlot(const Player &player)
{
    int maxSlots = player.maxSlot;
    for (int i = 1; i <= maxSlots; i++)
    {
        if (!player.inventory.contains(i))
        {
            return i;
        }
    }
    return -1;
}

int GetItemCount(const Player &player, const std::string &item)
{
    return SearchItem(player, item).totalCount;
}

bool SetMaxWeight(Player &player, int maxWeight)
{

    if (player.weight > maxWeight)
    {
        return false;
    }
    player.maxWeight = maxWeight;
    return true;
}

ItemSearchResult SearchItem(const Player &player, const std::string &item)
{
    ItemSearchResult result;

    if (!items.contains(item))
    {
        return result;
    }

    for (const auto &[slot, data] : player.inventory)
    {
        if (data.item == item)
        {
            result.slots.push_back(slot);
            result.totalCount += data.count;
        }
    }

    return result;
}

InventoryResult CanCarryItem(const Player &player, const std::string &item, int count)
{

    if (!items.contains(item))
    {
        return InventoryResult::InvalidItem;
    }
    if (count <= 0)
    {
        return InventoryResult::InvalidCount;
    }
    const Item &itemData = items.at(item);
    std::int64_t totalWeightItem =
        player.weight +
        (static_cast<std::int64_t>(itemData.weight) * count);

    if (totalWeightItem > player.maxWeight)
    {
        return InventoryResult::NotEnoughWeight;
    }
    int emptySlots = player.maxSlot - static_cast<int>(player.inventory.size());
    if (itemData.stack)
    {
        auto result = SearchItem(player, item);
        return (!result.slots.empty() || emptySlots >= 1)
                   ? InventoryResult::Success
                   : InventoryResult::NotEnoughSlots;
    }

    return (emptySlots >= count)
               ? InventoryResult::Success
               : InventoryResult::NotEnoughSlots;
}

InventoryResult AddItem(Player &player, const std::string &item, int count)

{
    auto result = CanCarryItem(player, item, count);
    if (result != InventoryResult::Success)
    {
        return result;
    }
    const Item &itemData = items.at(item);
    std::int64_t totalWeightItem =
        player.weight +
        (static_cast<std::int64_t>(itemData.weight) * count);

    if (itemData.stack)
    {
        for (auto &[slot, data] : player.inventory)
        {
            if (data.item == item)
            {
                data.count += count;
                player.weight = totalWeightItem;
                return InventoryResult::Success;
            }
        }
        int slot = GetEmptySlot(player);
        if (slot == -1)
        {
            return InventoryResult::NotEnoughSlots;
        }
        player.inventory[slot] = {
            .item = item,
            .count = count,
            .metadata = {}};
        player.weight = totalWeightItem;
        return InventoryResult::Success;
    }
    else
    {
        for (int i = 0; i < count; i++)
        {
            int slot = GetEmptySlot(player);

            player.inventory[slot] = {
                .item = item,
                .count = 1,
                .metadata = {}};
        }
        player.weight = totalWeightItem;
        return InventoryResult::Success;
    };
}

InventoryResult RemoveItem(Player &player, const std::string &item, int count)
{
    if (!items.contains(item))
    {
        return InventoryResult::InvalidItem;
    }
    if (count <= 0)
    {
        return InventoryResult::InvalidCount;
    }
    auto res = SearchItem(player, item);
    if (res.totalCount < count)
    {
        return InventoryResult::NotEnoughItem;
    }
    const Item &itemData = items.at(item);
    int remaining = count;
    for (int slot : res.slots)
    {
        if (remaining <= 0)
        {
            break;
        }
        InventoryItem &invItem = player.inventory.at(slot);
        if (invItem.count <= remaining)
        {
            int taken = invItem.count;
            remaining -= taken;
            player.weight -= itemData.weight * taken;
            player.inventory.erase(slot);
        }
        else
        {
            invItem.count -= remaining;
            player.weight -= itemData.weight * remaining;
            remaining = 0;
        }
    }
    assert(player.weight >= 0);
    return InventoryResult::Success;
}

void ShowInventory(const Player &player)
{
    std::cout << "\n========== AETHER INVENTORY ==========\n";

    std::cout << "Player : " << player.name << "\n";

    std::cout << "Slots  : "
              << player.inventory.size()
              << "/" << player.maxSlot << "\n";

    std::cout << "Weight : "
              << player.weight
              << "/" << player.maxWeight << " g\n\n";

    std::cout << std::left
              << std::setw(8) << "Slot"
              << std::setw(15) << "Item"
              << std::setw(15) << "Label"
              << std::setw(10) << "Count"
              << std::setw(15) << "Unit Weight"
              << std::setw(15) << "Total Weight"
              << std::setw(8) << "Stack"
              << "\n";

    std::cout << std::string(86, '-') << "\n";

    for (int slot = 1; slot <= player.maxSlot; slot++)
    {
        if (!player.inventory.contains(slot))
        {
            std::cout << std::setw(8) << slot
                      << std::setw(15) << "[Empty]"
                      << "\n";

            continue;
        }

        const InventoryItem &data = player.inventory.at(slot);
        const Item &itemData = items.at(data.item);

        std::cout << std::setw(8) << slot
                  << std::setw(15) << data.item
                  << std::setw(15) << itemData.label
                  << std::setw(10) << data.count
                  << std::setw(15) << itemData.weight
                  << std::setw(15) << itemData.weight * data.count
                  << std::setw(8) << (itemData.stack ? "Yes" : "No")
                  << "\n";
    }

    std::cout << std::string(86, '-') << "\n";

    std::cout << "Available slots: "
              << player.maxSlot - player.inventory.size()
              << "\n";
}