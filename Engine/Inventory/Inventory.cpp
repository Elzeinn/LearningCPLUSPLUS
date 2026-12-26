#include "Inventory.h"
#include <iostream>
#include <iomanip>
#include <cassert>
#include <cstdint>
#include <sstream>
#include <type_traits>
#include <optional>
#include <utility>
#include <algorithm>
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
    case InventoryResult::InvalidSlot:
        return "Slot Tidak valid";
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

int GetItemCount(const Player &player, const std::string &item, const std::optional<Metadata> &metadata)
{
    return SearchItem(player, item, metadata).totalCount;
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

std::int64_t CalculateWeight(const Player &player)
{
    std::int64_t total = 0;
    for (const auto &[slot, data] : player.inventory)
    {
        auto it = items.find(data.item);
        if (it == items.end())
        {
            return -1;
        }
        const Item &itemData = it->second;
        total += static_cast<std::int64_t>(itemData.weight) * data.count;
    }
    return total;
}

std::optional<Metadata> GetMetadata(const Player &player, int slot)
{
    auto it = player.inventory.find(slot);
    if (it == player.inventory.end())
    {
        return std::nullopt;
    }
    return it->second.metadata;
}

InventoryResult MoveSlot(Player &player, int fromSlot, int toSlot)
{
    if (toSlot < 1 || toSlot > player.maxSlot || fromSlot < 1 || fromSlot > player.maxSlot)
    {
        return InventoryResult::InvalidSlot;
    }

    auto itFrom = player.inventory.find(fromSlot);
    if (itFrom == player.inventory.end())
    {
        return InventoryResult::InvalidSlot;
    }

    if (fromSlot == toSlot)
    {
        return InventoryResult::Success;
    }

    auto itTo = player.inventory.find(toSlot);

    if (itTo == player.inventory.end())
    {
        player.inventory[toSlot] = std::move(itFrom->second);
        player.inventory.erase(fromSlot);
        return InventoryResult::Success;
    }

    const Item &itemData = items.at(itFrom->second.item);
    if (itFrom->second.item == itTo->second.item && itemData.stack && itFrom->second.metadata == itTo->second.metadata)
    {
        itTo->second.count += itFrom->second.count;
        player.inventory.erase(itFrom);
        return InventoryResult::Success;
    }

    std::swap(itFrom->second, itTo->second);
    return InventoryResult::Success;
}

InventoryResult SetDurability(Player &player, int slot, int durability)

{
    if (slot < 1 || slot > player.maxSlot)
    {
        return InventoryResult::InvalidSlot;
    }
    auto itFrom = player.inventory.find(slot);
    if (itFrom == player.inventory.end())
    {
        return InventoryResult::InvalidSlot;
    }
    auto &meta = itFrom->second.metadata;
    auto itDur = meta.find("durability");
    if (itDur == meta.end())
    {
        return InventoryResult::InvalidItem;
    }
    if (!std::holds_alternative<int>(itDur->second))
    {
        return InventoryResult::InvalidItem;
    }
    auto *dur = std::get_if<int>(&itDur->second);
    if (dur == nullptr)
        return InventoryResult::InvalidItem;
    *dur = std::clamp(durability, 0, 100);

    return InventoryResult::Success;
}

InventoryResult SetMetadata(Player &player, int slot, const Metadata &metadata)
{
    auto it = player.inventory.find(slot);
    if (it == player.inventory.end())
    {
        return InventoryResult::InvalidSlot;
    }
    it->second.metadata = metadata;
    return InventoryResult::Success;
}

ItemSearchResult SearchItem(const Player &player, const std::string &item, const std::optional<Metadata> &metadata)
{
    ItemSearchResult result;

    if (!items.contains(item))
    {
        return result;
    }

    for (const auto &[slot, data] : player.inventory)
    {
        if (data.item != item)
        {
            continue;
        }
        if (metadata.has_value() && data.metadata != *metadata)
        {
            continue;
        }
        result.slots.push_back(slot);
        result.totalCount += data.count;
    }

    return result;
}

InventoryResult CanCarryItem(const Player &player, const std::string &item, int count, const Metadata &metadata)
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
        for (const auto &[slot, data] : player.inventory)
        {
            if (data.item == item && data.metadata == metadata)
            {
                return InventoryResult::Success;
            }
        }

        return (emptySlots >= 1)
                   ? InventoryResult::Success
                   : InventoryResult::NotEnoughSlots;
    }

    return (emptySlots >= count)
               ? InventoryResult::Success
               : InventoryResult::NotEnoughSlots;
}

InventoryResult AddItem(Player &player, const std::string &item, int count, const Metadata &metadata)
{
    if (auto result = CanCarryItem(player, item, count, metadata); result != InventoryResult::Success)
    {
        return result;
    }

    const Item &itemData = items.at(item);
    const int emptySlots = player.maxSlot - static_cast<int>(player.inventory.size());

    if (itemData.stack)
    {
        for (auto &[slot, data] : player.inventory)
        {
            if (data.item == item && data.metadata == metadata)
            {
                data.count += count;
                player.weight += itemData.weight * count;
                assert(CalculateWeight(player) == player.weight);
                return InventoryResult::Success;
            }
        }

        if (emptySlots < 1)
        {
            return InventoryResult::NotEnoughSlots;
        }

        player.inventory[GetEmptySlot(player)] = {
            .item = item,
            .count = count,
            .metadata = metadata};
    }
    else
    {
        if (emptySlots < count)
        {
            return InventoryResult::NotEnoughSlots;
        }

        for (int i = 0; i < count; i++)
        {
            player.inventory[GetEmptySlot(player)] = {
                .item = item,
                .count = 1,
                .metadata = metadata};
        }
    }

    player.weight += static_cast<std::int64_t>(itemData.weight) * count;
    assert(CalculateWeight(player) == player.weight);
    return InventoryResult::Success;
}

InventoryResult RemoveItem(Player &player, const std::string &item, int count, const std::optional<Metadata> &metadata)
{
    if (!items.contains(item))
    {
        return InventoryResult::InvalidItem;
    }
    if (count <= 0)
    {
        return InventoryResult::InvalidCount;
    }
    auto res = SearchItem(player, item, metadata);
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
            player.weight -= static_cast<std::int64_t>(itemData.weight) * taken;
            player.inventory.erase(slot);
            assert(CalculateWeight(player) == player.weight);
        }
        else
        {
            invItem.count -= remaining;
            player.weight -= static_cast<std::int64_t>(itemData.weight) * remaining;
            remaining = 0;
        }
    }
    assert(CalculateWeight(player) == player.weight);
    return InventoryResult::Success;
}

InventoryResult RemoveItemFromSlot(Player &player, int slot, int count)
{
    if (slot < 1 || slot > player.maxSlot)
    {
        return InventoryResult::InvalidSlot;
    }
    if (count <= 0)
    {
        return InventoryResult::InvalidCount;
    }

    auto itFrom = player.inventory.find(slot);
    if (itFrom == player.inventory.end())
    {
        return InventoryResult::InvalidSlot;
    }
    if (itFrom->second.count < count)
    {
        return InventoryResult::NotEnoughItem;
    }

    const int itemWeight = items.at(itFrom->second.item).weight;

    if (itFrom->second.count == count)
    {
        player.inventory.erase(itFrom);
    }
    else
    {
        itFrom->second.count -= count;
    }

    player.weight -= static_cast<std::int64_t>(itemWeight) * count;
    assert(CalculateWeight(player) == player.weight);
    return InventoryResult::Success;
}

std::string FormatMetadata(const Metadata &metadata)
{
    std::ostringstream output;

    output << "{";

    bool first = true;

    for (const auto &[key, value] : metadata)
    {
        if (!first)
        {
            output << ", ";
        }

        output << key << " = ";

        std::visit([&output](const auto &data)
                   {
            using T = std::decay_t<decltype(data)>;

            if constexpr (std::is_same_v<T, std::string>)
            {
                output << std::quoted(data);
            }
            else
            {
                output << std::boolalpha << data;
            } }, value);

        first = false;
    }

    output << "}";

    return output.str();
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
              << "Metadata"
              << "\n";

    std::cout << std::string(130, '-') << "\n";

    for (int slot = 1; slot <= player.maxSlot; slot++)
    {
        if (!player.inventory.contains(slot))
        {
            std::cout << std::setw(8) << slot
                      << std::setw(15) << "[Empty]"
                      << std::setw(15) << "-"
                      << std::setw(10) << "-"
                      << std::setw(15) << "-"
                      << std::setw(15) << "-"
                      << std::setw(8) << "-"
                      << "{}"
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
                  << FormatMetadata(data.metadata)
                  << "\n";
    }

    std::cout << std::string(130, '-') << "\n";

    std::cout << "Available slots: "
              << player.maxSlot - player.inventory.size()
              << "\n";
}