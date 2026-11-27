#include <algorithm>
#include <iostream>
#include <optional>
#include <vector>

template <typename T>
T Larger(T a, T b) // T dideduksi dari dua argumen dengan tipe yang sama.
{
    return a < b ? b : a;
}

std::optional<int> Highest(std::vector<int> scores) // Salin agar input asli tidak berubah.
{
    if (scores.empty()) return std::nullopt;
    std::sort(scores.begin(), scores.end(), [](int a, int b) { return a > b; });
    return scores.front();
}

int main()
{
    std::cout << Larger(3, 5) << ' ' << Larger(1.5f, 0.5f) << '\n';
    const auto score = Highest({5, 20, 10});
    if (score) std::cout << "Top score: " << *score << '\n';
    return score == 20 && !Highest({}) ? 0 : 1;
}
