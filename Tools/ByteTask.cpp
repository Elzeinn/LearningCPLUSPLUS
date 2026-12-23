
#include <span>
#include <iostream>
#include <cstddef>
#include <cstdlib>
#include <span>
#include <iomanip>
int main()
{
    int numbers[2] = {0x11223344, 100};

    auto bytesData = std::as_bytes(std::span{&numbers, 1});

    const char *text = "AB";
    std::cout << text << "| " << static_cast<const void *>(text) << "\n";

    for (int i = 0; i < 3; i++)
        std::cout << i << ": " << static_cast<int>(text[i]) << "\n"; // 65, 66, 0

    // for (std::size_t i = 0; i < bytesData.size(); i++)
    // {
    //     std::cout
    //         << "Offset " << std::dec << i
    //         << " | Address "
    //         << static_cast<const void *>(&bytesData[i])
    //         << " | ";

    //     std::cout
    //         << "0x"
    //         << std::hex
    //         << std::uppercase
    //         << std::setw(2)
    //         << std::setfill('0') << std::to_integer<unsigned int>(bytesData[i])
    //         << "\n";
    // }

    system("pause");
    return 0;
}