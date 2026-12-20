#include "Hex/GridPolicy_Base.hpp"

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
