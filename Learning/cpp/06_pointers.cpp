#include <iostream>

struct Block
{
    int durability{100};
};

Block* FindBlock(Block& block, bool inReach)
{
    return inReach ? &block : nullptr; // Pinjam objek milik pemanggil.
}

int main()
{
    Block block;
    Block* target = FindBlock(block, true);
    if (target != nullptr)
    {
        target->durability -= 25; // Sama dengan (*target).durability.
        std::cout << "Alamat block: " << static_cast<const void*>(target) << '\n';
        std::cout << "Durability: " << (*target).durability << '\n';
    }

    const Block* readOnly = &block; // Akses baca lewat pointer ini.
    Block* const fixedAddress = &block; // Pointer ini tidak bisa diarahkan ulang.
    std::cout << readOnly->durability << ' ' << fixedAddress->durability << '\n';

    target = FindBlock(block, false);
    if (target == nullptr) std::cout << "Tidak ada block dalam jangkauan.\n";
    // Jangan return alamat variabel lokal dari fungsi atau dereference nullptr.
    return block.durability == 75 && target == nullptr ? 0 : 1;
}
