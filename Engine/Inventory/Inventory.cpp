#include "Inventory.h"
#include <iostream>
#include <iomanip>
#include <cassert>

// Inventory.cpp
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
    int count = 0;
    for (auto &[slot, data] : player.inventory)
    {
        if (data.item == item)
        {
            count += data.count;
        }
    }
    return count;
}

bool SetMaxWeight(Player &player, int maxWeight)
{
    int totalWeight = player.weight + maxWeight;
    if (maxWeight < 0)
    {
        return false;
    }
    if (totalWeight < player.weight)
    {
        return false;
    }
    player.maxWeight = maxWeight;
    return true;
}

bool CanCarryItem(const Player &player, const std::string &item, int count)
{

    if (!items.contains(item))
    {
        std::cout << "Item tidak ditemukan \n";
        return false;
    }
    if (count <= 0)
    {
        std::cout << "Jumlah tidak bisa \n";
        return false;
    }
    const Item &itemData = items.at(item);
    int totalWeightItem = (player.weight) + (itemData.weight * count);

    if (totalWeightItem > player.maxWeight)
    {
        std::cout << "Inventory Full\n";
        return false; // inventory full
    }
    int emptySlots = player.maxSlot - static_cast<int>(player.inventory.size());
    if (itemData.stack)
    {
        auto result = SearchItem(player, item);
        return !result.slots.empty() || emptySlots >= 1;
    }

    return emptySlots >= count;
}

bool AddItem(Player &player, const std::string &item, int count)

{

    if (!CanCarryItem(player, item, count))
    {
        return false;
    }
    const Item &itemData = items.at(item);
    int totalWeightItem = (player.weight) + (itemData.weight * count);

    if (itemData.stack)
    {
        for (auto &[slot, data] : player.inventory)
        {
            if (data.item == item)
            {
                data.count += count;
                player.weight = totalWeightItem;
                return true;
            }
        }
        int slot = GetEmptySlot(player);
        if (slot == -1)
        {
            std::cout << "[ERROR] Slot penuh\n";
            return false;
        }
        player.inventory[slot] = {
            .item = item,
            .count = count,
            .metadata = {}};
        player.weight = totalWeightItem;
        return true;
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
        return true;
    };
}

ItemSearchResult SearchItem(const Player &player, const std::string &item)
{
    ItemSearchResult result;

    if (!items.contains(item))
    {
        std::cout << "Item tidak ditemukan \n";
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

bool RemoveItem(Player &player, const std::string &item, int count)
{
    if (!items.contains(item))
    {
        std::cout << "Item tidak ditemukan \n";
        return false;
    }
    if (count <= 0)
    {
        std::cout << "Jumlah tidak bisa \n";
        return false;
    }
    auto res = SearchItem(player, item);
    if (res.totalCount < count)
    {
        std::cout << "Jumlah item tidak mencukupi \n";
        return false;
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
    return true;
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