#include <iostream>
#include <memory>
#include <string_view>

class Interactable
{
public:
    virtual ~Interactable() = default; // Aman dihancurkan lewat base class.
    virtual std::string_view Use() const = 0; // Pure virtual: subclass wajib mengisi.
};

class Chest final : public Interactable
{
public:
    std::string_view Use() const override { return "Buka chest"; }
};

class Beacon final : public Interactable
{
public:
    std::string_view Use() const override { return "Nyalakan beacon"; }
};

void UseObject(const Interactable& object)
{
    std::cout << object.Use() << '\n'; // Fungsi dipilih sesuai tipe objek asli.
}

int main()
{
    const Chest chest;
    UseObject(chest);
    const std::unique_ptr<Interactable> beacon = std::make_unique<Beacon>();
    UseObject(*beacon);
    // Pakai inheritance bila beberapa tipe butuh kontrak yang benar-benar sama.
}
