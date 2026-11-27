#include <iostream>
#include <memory>
#include <utility>
#include <vector>

struct Resource
{
    int id;
    explicit Resource(int value) : id{value} { std::cout << "Buat " << id << '\n'; }
    ~Resource() { std::cout << "Lepas " << id << '\n'; }
};

void ManualDemo()
{
    // Hanya untuk memahami new/delete. Di fitur baru gunakan RAII.
    int* value = new int{42};
    const int copy = *value;
    delete value; // new[] pasangannya delete[]; jangan dicampur.
    value = nullptr; // Tidak memperbaiki alias lain yang menunjuk alamat lama.
    std::cout << "Salinan: " << copy << '\n';
}

int main()
{
    Resource automatic{1}; // Lifetime otomatis, biasanya disimpan di stack.
    ManualDemo();
    auto owner = std::make_unique<Resource>(2); // Objek dinamis, satu pemilik.
    const Resource* observer = owner.get(); // Pinjam, jangan delete.
    auto nextOwner = std::move(owner); // Pindahkan kepemilikan; owner kini kosong.
    if (owner || nextOwner.get() != observer || observer->id != 2) return 1;

    auto shared = std::make_shared<Resource>(3); // Gunakan jika memang perlu beberapa pemilik.
    const std::weak_ptr<Resource> watch = shared; // Mengamati tanpa mempertahankan lifetime.
    {
        auto secondOwner = shared;
        if (const auto pinned = watch.lock()) std::cout << "Masih hidup: " << pinned->id << '\n';
    }
    shared.reset(); // Pemilik terakhir hilang; watch kini expired.
    if (!watch.expired()) return 1;

    std::vector<int> blocks(4, 1); // Vector mengurus buffer dinamisnya sendiri.
    std::cout << "Block pertama: " << blocks.front() << '\n';
    // Destructor otomatis melepas resource yang masih dimiliki saat keluar scope.
}
