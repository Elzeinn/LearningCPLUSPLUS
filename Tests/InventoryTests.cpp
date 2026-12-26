#include "../Engine/Inventory/Inventory.h"
#include <cassert>
#include <iostream>

void TestAddSuccess()
{
    Player player = {
        .name = "Elzein",
        .inventory = {},
        .maxSlot = 10,
        .weight = 0,
        .maxWeight = 10000,
    };
    InventoryResult res = AddItem(player, "burger", 2);
    assert(res == InventoryResult::Success);
    assert(player.weight == 8000);
    assert(CalculateWeight(player) == player.weight);
}

void TestAddOverweight()
{
    Player player = {
        .name = "Elzein",
        .inventory = {},
        .maxSlot = 10,
        .weight = 0,
        .maxWeight = 5000,
    };

    InventoryResult res = AddItem(player, "burger", 2);

    assert(res == InventoryResult::NotEnoughWeight);
    assert(player.inventory.empty());
    assert(player.weight == 0);
}

void TestInvalidItem()
{
    Player player = {
        .name = "Elzein",
        .inventory = {},
        .maxSlot = 10,
        .weight = 0,
        .maxWeight = 5000,
    };

    InventoryResult res = AddItem(player, "unknown", 2);
    assert(res == InventoryResult::InvalidItem);
}
void TestInvalidCount()
{
    Player player = {
        .name = "Elzein",
        .inventory = {},
        .maxSlot = 10,
        .weight = 0,
        .maxWeight = 5000,
    };

    InventoryResult res = AddItem(player, "burger", 0);
    assert(res == InventoryResult::InvalidCount);
}

void TestCalculateWeight()
{
    Player player = {
        .name = "Elzein",
        .inventory = {
            {1, {.item = "burger", .count = 2}},
            {2, {.item = "water", .count = 1}},
        },
    };
    assert(CalculateWeight(player) == 10000);
}

void TestCalculateWeightEmpty()
{
    Player player = {.name = "Elzein"};
    assert(CalculateWeight(player) == 0);
}

void TestCalculateWeightUnknownItem()
{
    Player player = {
        .name = "Elzein",
        .inventory = {{1, {.item = "unknown", .count = 1}}},
    };
    assert(CalculateWeight(player) == -1);
}

void TestAddStackable()
{
    Player player{.name = "Elzein", .weight = 0, .maxWeight = 100000};
    assert(AddItem(player, "burger", 2) == InventoryResult::Success);
    assert(player.weight == 8000);
    assert(player.inventory.size() == 1);
    assert(CalculateWeight(player) == player.weight);
}

void TestRemoveNotEnough()
{
    Player player = {
        .name = "Elzein",
        .inventory = {
            {1, {.item = "burger", .count = 2}},
        },
        .maxSlot = 10,
        .weight = 8000,
        .maxWeight = 10000,
    };
    assert(RemoveItem(player, "burger", 3) == InventoryResult::NotEnoughItem);
    assert(player.inventory.size() == 1);
    assert(CalculateWeight(player) == player.weight);
}

void TestRemoveFullSlot()
{
    Player player = {
        .name = "Elzein",
        .inventory = {
            {1, {.item = "burger", .count = 2}},
        },
        .maxSlot = 10,
        .weight = 8000,
        .maxWeight = 10000,
    };
    assert(RemoveItem(player, "burger", 2) == InventoryResult::Success);
    assert(player.inventory.empty());
    assert(player.weight == 0);
    assert(CalculateWeight(player) == player.weight);
}

void TestRemovePartial()
{
    Player player = {
        .name = "Elzein",
        .inventory = {
            {1, {.item = "burger", .count = 2}},
        },
        .maxSlot = 10,
        .weight = 8000,
        .maxWeight = 10000,
    };
    assert(RemoveItem(player, "burger", 1) == InventoryResult::Success);
    assert(player.inventory.size() == 1);
    assert(player.inventory.at(1).count == 1);
    assert(player.weight == 4000);
}

void TestMoveToEmpty()
{
    Player player = {
        .name = "Elzein",
        .inventory = {
            {1, {.item = "burger", .count = 2}},
        },
        .maxSlot = 10,
        .weight = 8000,
        .maxWeight = 10000,
    };
    assert(MoveSlot(player, 1, 5) == InventoryResult::Success);
    assert(!player.inventory.contains(1));
    assert(player.weight == 8000);
}

void TestMoveMergeStack()
{
    Player player = {
        .name = "Elzein",
        .inventory = {
            {1, {.item = "burger", .count = 2, .metadata = {{"quality", 50}, {"expired", false}}}},
            {2, {.item = "burger", .count = 3, .metadata = {{"quality", 50}, {"expired", false}}}},
        },
        .maxSlot = 10,
        .weight = 20000,
        .maxWeight = 20000,
    };
    assert(MoveSlot(player, 2, 1) == InventoryResult::Success);
    assert(player.inventory.size() == 1);
    assert(player.inventory.at(1).count == 5);
}

void TestAddStackMerge()
{
    Player player = {
        .name = "Elzein",
        .inventory = {
            {1, {.item = "burger", .count = 2, .metadata = {{"quality", 50}, {"expired", false}}}},
        },
        .maxSlot = 10,
        .weight = 8000,
        .maxWeight = 20000,
    };
    assert(AddItem(player, "burger", 3, {{"quality", 50}, {"expired", false}}) == InventoryResult::Success);
    assert(player.inventory.size() == 1);
    assert(player.inventory.at(1).count == 5);
    assert(player.weight == 20000);
    assert(CalculateWeight(player) == player.weight);
}

void TestRemoveItemFromSlot()
{
    auto makeBasePlayer = []() -> Player
    {
        return {
            .name = "Elzein",
            .inventory = {
                {1, {.item = "burger", .count = 2, .metadata = {{"quality", 50}, {"expired", false}}}},
            },
            .maxSlot = 10,
            .weight = 8000,
            .maxWeight = 20000,
        };
    };
    {
        Player player = makeBasePlayer();
        auto res = RemoveItemFromSlot(player, 1, 1);
        assert(res == InventoryResult::Success);
        assert(player.inventory.contains(1));
        assert(player.inventory.at(1).count == 1);
        assert(player.weight == 4000);
    }

    {
        Player player = makeBasePlayer();
        auto res = RemoveItemFromSlot(player, 1, 2);
        assert(res == InventoryResult::Success);
        assert(!player.inventory.contains(1));
        assert(player.weight == 0);
    }

    {
        Player player = makeBasePlayer();
        auto res = RemoveItemFromSlot(player, 1, 3);
        assert(res == InventoryResult::NotEnoughItem);
        assert(player.inventory.contains(1));
        assert(player.inventory.at(1).count == 2);
        assert(player.weight == 8000);
    }

    {
        Player player = makeBasePlayer();
        auto res = RemoveItemFromSlot(player, 2, 1);
        assert(res == InventoryResult::InvalidSlot);
        assert(player.inventory.size() == 1);
        assert(player.weight == 8000);
    }

    {
        Player player = makeBasePlayer();
        assert(RemoveItemFromSlot(player, 0, 1) == InventoryResult::InvalidSlot);
        assert(RemoveItemFromSlot(player, player.maxSlot + 1, 1) == InventoryResult::InvalidSlot);
        assert(player.weight == 8000);
    }

    {
        Player player = makeBasePlayer();
        assert(RemoveItemFromSlot(player, 1, 0) == InventoryResult::InvalidCount);
        assert(RemoveItemFromSlot(player, 1, -1) == InventoryResult::InvalidCount);
        assert(player.inventory.at(1).count == 2);
        assert(player.weight == 8000);
    }

    {
        Player player = makeBasePlayer();
        const int waterWeight = items.at("water").weight;
        player.inventory[2] = {.item = "water", .count = 1, .metadata = {}};
        player.weight += waterWeight;

        auto res = RemoveItemFromSlot(player, 2, 1);
        assert(res == InventoryResult::Success);
        assert(!player.inventory.contains(2));
        assert(player.weight == 8000);
    }
}
int main()
{

    TestRemoveNotEnough();
    TestRemoveFullSlot();
    TestRemovePartial();
    TestMoveToEmpty();
    TestMoveMergeStack();
    TestAddStackMerge();
    TestRemoveItemFromSlot();
    TestAddSuccess();
    TestAddOverweight();
    TestInvalidItem();
    TestInvalidCount();
    TestAddStackable();
    TestCalculateWeight();
    TestCalculateWeightEmpty();
    TestCalculateWeightUnknownItem();
    std::cout
        << "Semua test selesai.\n";
    std::cout << "Tekan Enter untuk keluar...";
    std::cin.get();
    return 0;
}
