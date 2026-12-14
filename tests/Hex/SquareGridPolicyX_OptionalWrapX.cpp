#include "Hex/SquareGridPolicyX_OptionalWrapX.hpp"

#include <limits>
#include <stdexcept>

void check_grid_bounds();
void check_hex_data();
void check_dynamic_grids();
void check_grid_helpers();

int main() {
    check_grid_bounds();
    check_hex_data();
    check_dynamic_grids();
    check_grid_helpers();
    static_assert(sizeof(HEXVec_i) == 12 && sizeof(Hex::SquareGridPolicyX_OptionalWrapX) == 12);
    Hex::SquareGridPolicyX_OptionalWrapX policy;
    policy.m_i2Dims = {5, 4};
    const HEXVec_i origin;
    if (origin.i != 0 || origin.j != 0 || origin.k != 0)
        throw std::runtime_error("default cube coordinates");
    HEXVec_i original(7, -3);
    if (original.i != 7 || original.j != -3 || original.k != -4)
        throw std::runtime_error("third cube component");
    original.k = 81;
    const HEXVec_i copy(original);
    if (copy.i != 7 || copy.j != -3 || copy.k != 81 || policy.ToGridFromHex(copy).i != 5)
        throw std::runtime_error("copy retains k, grid projection ignores it");

    constexpr int low = std::numeric_limits<int>::min(), high = std::numeric_limits<int>::max();
    struct Case { int x, y, q, wrapped; };
    for (auto [x, y, q, wrapped] : {
            Case{0, 0, 0, 0}, Case{4, 3, 3, 4}, Case{5, 2, 4, 0},
            Case{-1, 1, -1, 4}, Case{-10, 2, -11, 0}, Case{-163, 3, -164, 2},
            Case{13, -3, 15, 3}, Case{1, 4, -1, 1},
            Case{low, 2, high, 2}, Case{high, -1, low, 2}}) {
        const FGXInt2 grid(x, y);
        const auto hex = policy.ToHexFromGrid(grid);
        const auto raw = policy.ToGridFromHex(hex);
        if (hex.i != q || hex.j != y || hex.k != int(0u - unsigned(q) - unsigned(y)) ||
            raw.i != x || raw.j != y)
            throw std::runtime_error("unwrapped signed row conversion");
        for (bool wrap : {false, true}) {
            const auto from_grid = policy.ToIndexFromGrid(grid);
            const auto from_hex = policy.ToIndexFromHex(hex);
            const int col = wrap ? wrapped : x;
            const bool valid = col >= 0 && col < 5 && y >= 0 && y < 4;
            if (from_grid.i != col || from_hex.i != col || from_grid.j != y || from_hex.j != y ||
                policy.IsPositionValid(grid) != valid || policy.IsPositionValid(hex) != valid ||
                policy.ToGridFromHex(hex).i != x || policy.ToHexFromGrid(grid).i != q)
                throw std::runtime_error("index normalization and position checks");
            policy.SetWrapX(!wrap);
        }
    }
}
