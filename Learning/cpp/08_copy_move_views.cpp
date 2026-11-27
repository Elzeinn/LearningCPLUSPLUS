#include <iostream>
#include <span>
#include <utility>
#include <vector>

int Total(std::span<const int> values) // View non-owning: tidak menyalin elemen.
{
    int total{};
    for (int value : values) total += value;
    return total;
}

int main()
{
    std::vector<int> original{1, 2, 3};
    auto copy = original; // Salinan mandiri.
    copy[0] = 4;
    auto inventory = std::move(copy); // Vector dapat mengambil buffer milik copy.
    // copy valid, tetapi isinya tidak ditentukan. Boleh langsung diisi ulang.
    copy = {9};

    const auto firstTwo = std::span<const int>{inventory}.first(2);
    std::cout << "Total awal: " << Total(original) << '\n';
    std::cout << "Total dua slot: " << Total(firstTwo) << '\n';
    // Jangan gunakan firstTwo setelah inventory mati atau buffer-nya berpindah.
    // push_back/reserve dapat merealokasi buffer dan menginvalidasi view/pointer.
    return Total(original) == 6 && Total(firstTwo) == 6 && inventory.size() == 3 ? 0 : 1;
}
