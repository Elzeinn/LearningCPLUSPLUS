#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>

void WriteDemo(const std::string& path)
{
    std::ofstream file{path}; // RAII: destructor menutup stream.
    file << "wood 3\n";
    file.close(); // Tutup eksplisit agar error tulis/close bisa diperiksa.
    if (!file) throw std::runtime_error{"Tidak dapat menulis " + path};
}

int ReadWood(const std::string& path)
{
    std::ifstream file{path};
    std::string item;
    int count{};
    if (!(file >> item >> count) || item != "wood" || count < 0)
    {
        throw std::runtime_error{"Save tidak dapat dibaca atau format tidak valid: " + path};
    }
    return count;
}

int main(int argc, char* argv[])
{
    try
    {
        // Jika diberi path, hanya baca. Buat file demo hanya jika belum ada.
        const std::string path = argc > 1 ? argv[1] : "aether_lesson10_demo.txt";
        if (argc == 1 && !std::filesystem::exists(path)) WriteDemo(path);
        const int count = ReadWood(path);
        std::cout << "Wood dari file: " << count << '\n';
        return argc > 1 || count == 3 ? 0 : 1;
    }
    catch (const std::exception& error)
    {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
