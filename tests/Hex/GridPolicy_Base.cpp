#include "Hex/EnumerateNeighborhood.hpp"
#include <vector>

#include <stdexcept>
#include <climits>

void check_grid_bounds() {
    static_assert(sizeof(FGXInt2) == 8 && sizeof(Hex::GridPolicy_Base) == 8);
    FGXInt2 sum(INT_MAX, INT_MIN);
    if (&(sum += {1, -1}) != &sum || sum.i != INT_MIN || sum.j != INT_MAX)
        throw std::runtime_error("coordinate addition wraps each signed component");
    sum += sum;
    if (sum.i != 0 || sum.j != -2) throw std::runtime_error("aliased addition");
    HEXVec_i vec(1, 2), assigned;
    vec.k = 9;
    assigned = vec;
    if (assigned.i != 1 || assigned.j != 2 || assigned.k != 9)
        throw std::runtime_error("copy assignment preserves all three components");
    HEXVec_i raw(INT_MAX, INT_MIN, 9);
    auto snapshot = (raw += HEXVec_i(1, -1, 72));
    raw += raw;
    if (snapshot.i != INT_MIN || snapshot.j != INT_MAX || snapshot.k != 1 ||
        raw.i || raw.j != -2 || raw.k != 2)
        throw std::runtime_error("hex addition normalizes k and returns an independent value");

    const HEXVec_i center(0, 0, 9);
    std::vector<HEXVec_i> points;
    auto collect = [&](const HEXVec_i& point) {
        if (points.empty() && &point != &center) throw std::runtime_error("borrow the original center");
        if (point.i + point.j + point.k != 9) throw std::runtime_error("translation lost explicit k");
        points.push_back(point);
        return false;
    };
    Hex::EnumerateNeighborhood(center, 0, collect);
    if (points.size() != 1) throw std::runtime_error("radius zero visits only the center");
    points.clear();
    Hex::EnumerateNeighborhood(center, 3, collect);
    constexpr int expected[][2] = {{0,0}, {0,1}, {-1,0}, {1,-1}, {0,-1}, {1,0}, {-1,1},
        {0,2}, {-1,2}, {-2,0}, {-1,-1}, {2,-2}, {2,-1}, {0,-2}, {1,-2}, {2,0}, {1,1},
        {-2,2}, {-2,1}, {0,3}, {-1,3}, {-2,3}};
    if (points.size() != 37) throw std::runtime_error("radius three count");
    for (unsigned n = 0; n < std::size(expected); ++n)
        if (points[n].i != expected[n][0] || points[n].j != expected[n][1])
            throw std::runtime_error("ordered hex corners and side steps");
    const FGXInt2 zero;
    Hex::GridPolicy_Base grid;
    if (zero.i || zero.j || grid.GetDims().i || grid.GetDims().j || grid.IsIndexValid(zero))
        throw std::runtime_error("default grid has no valid indices");

    grid.m_i2Dims = {4, 3};
    auto dims = grid.GetDims();
    if (dims.i != 4 || dims.j != 3) throw std::runtime_error("dimension order");
    dims.i = 9;
    if (grid.GetDims().i == dims.i || !grid.IsIndexValid(zero) || !grid.IsIndexValid({3, 2}) ||
        grid.IsIndexValid({4, 1}) || grid.IsIndexValid({1, 3}) ||
        grid.IsIndexValid({-1, 0}) || grid.IsIndexValid({0, -1}))
        throw std::runtime_error("independent signed bounds and dimensions by value");
}
