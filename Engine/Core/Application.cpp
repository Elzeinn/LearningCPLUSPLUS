#include "Application.h"
#include <string>
#include "../Inventory/Inventory.h"
#include "../Math/Vector3.h"
#include <iostream>

void PrintVector(Vector3 v)
{
    std::cout << "("
              << v.x << ", "
              << v.y << ", "
              << v.z << ")\n";
}

void Application::Initialize()
{
    m_Running = true;

    std::cout << "Aether Engine initialized\n";
}

void Application::Run()
{
    int pilihan = 0;
    Player player = {
        .name = "Elzein",
        .inventory = {},
        .maxSlot = 10,
        .weight = 0,
        .maxWeight = 10000,
    };

    while (m_Running)
    {
        std::cout << "\n=== MENU UTAMA ===\n";
        std::cout << "Berat Inventory Sekarang: " << player.weight << "/" << player.maxWeight << "\n";
        std::cout << "1. Tambah Item\n";
        std::cout << "2. Lihat Daftar Item\n";
        std::cout << "3. Set Berat Inventory\n";
        std::cout << "4. Hapus Item\n";
        std::cout << "5. Debug Item\n";
        std::cout << "0. Keluar\n";
        std::cout << "Pilih: ";
        if (!(std::cin >> pilihan))
        {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Input harus angka!\n";
            continue;
        }
        switch (pilihan)
        {
        case 1:
        {
            std::string nama;
            int jumlah;

            std::cout << "Masukkan nama: ";
            std::cin >> nama;
            std::cout << "Masukkan jumlah: ";
            std::cin >> jumlah;
            InventoryResult res = AddItem(player, nama, jumlah, {{"quality", 50}, {"expired", false}});
            ;
            if (res != InventoryResult::Success)
            {
                std::cout << GetInventoryErrorMessage(res) << "\n";
            }
            std::cout << "Berhasil memproses " << nama << " (" << jumlah << ")\n";
            break;
        }
        case 2:
        {
            ShowInventory(player);
            break;
        }
        case 3:
        {
            int jumlah;
            std::cout << "Masukkan jumlah beratnya (9000 / 9kg): ";
            std::cin >> jumlah;
            SetMaxWeight(player, jumlah);
            break;
        }
        case 4:
        {
            std::string nama;
            int jumlah;

            std::cout << "Masukkan nama: ";
            std::cin >> nama;
            std::cout << "Masukkan jumlah: ";
            std::cin >> jumlah;
            InventoryResult res = RemoveItem(player, nama, jumlah);
            if (res != InventoryResult::Success)
            {
                std::cout << GetInventoryErrorMessage(res) << "\n";
            }
            std::cout << "Berhasil memproses " << nama << " (" << jumlah << ")\n";
            break;
        }
        case 5:
        {
            // int *address = &player.weight;
            // std::cout << address << " | " << *address;
            // // *address = 12345;
            std::cout << player.inventory.size();
            break;
        }

        case 0:
            m_Running = false;
            break;
        default:
            std::cout << "Pilihan tidak valid.\n";
            break;
        }
    }
}

void Application::Shutdown()
{
    std::cout << "Aether Engine shutdown\n";
}