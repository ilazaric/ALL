#include <array>

void foo() {
    template for (auto [a, b] : std::array<std::array<int, 2>, 2>{}) {}
}
