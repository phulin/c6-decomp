#pragma once

#include "Hex/HexGridData.hpp"

#include <memory>
#include <type_traits>

struct HEXVec {
    float x, y, z, w;

    // Linux XP2 RVA 0x21679a0
    HEXVec() : x(0), y(0), z(0), w(1) {}
    // Linux XP2 RVA 0x2166bb0
    HEXVec(float i, float j) : x(i), y(j), z(-i - j), w(1) {}
    // Linux XP2 RVA 0x2167980
    HEXVec(const HEXVec& other) : x(other.x), y(other.y), z(other.z), w(1) {}
};

namespace Hex {

HEXVec_i RoundToInt(const HEXVec & pIn);

// Linux XP2 template HexGrid.initialize
template<class Grid>
void InitializeHexGridData(Grid* grid) {
    grid->m_pData = nullptr;
    grid->m_i2Dims.set(0, 0);
}

// Linux XP2 template HexGrid.detach
template<class Grid>
void ReleaseHexGridData(Grid* grid) {
    grid->m_pData = nullptr;
    grid->m_i2Dims.set(0, 0);
}

// Linux XP2 template HexGrid.release
template<class Grid, class Allocator>
void ReleaseHexGridData(Grid* grid, Allocator alloc) {
    alloc.LocalFree(grid->m_pData);
    grid->m_pData = nullptr;
    grid->m_i2Dims.set(0, 0);
}

// Linux XP2 template HexGrid.bind
template<class Grid>
void InitializeHexGridData(Grid* grid, FGXInt2 dims, const typename Grid::DATA_T& value,
                           typename Grid::DATA_T* data) {
    static_assert(std::is_trivially_copyable_v<typename Grid::DATA_T>);
    grid->m_i2Dims = dims;
    grid->m_pData = data;
    std::uninitialized_fill_n(data, dims.i * dims.j, value);
}

// Linux XP2 template HexGrid.allocate
template<class Grid, class Allocator>
    requires (!std::is_pointer_v<Allocator>)
void InitializeHexGridData(Grid* grid, FGXInt2 dims, const typename Grid::DATA_T& value,
                           Allocator alloc) {
    using T = typename Grid::DATA_T;
    const auto bytes = std::size_t(dims.i) * dims.j * sizeof(T);
    auto* data = static_cast<T*>(alloc.LocalAlloc(bytes, alignof(T)));
    InitializeHexGridData(grid, dims, value, data);
}

} // namespace Hex
