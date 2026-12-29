#pragma once

#include "CivTech/Libs/Math/Common/Math_HexGrid.parts/HexGridData.inl"

#include <memory>
#include <type_traits>

namespace Hex {

// Linux XP2 template HexGrid.initialize
// Linux XP2 RVA 0x2d074b0
// Linux XP2 RVA 0x2d1b590
// Linux XP2 RVA 0x2d1cee0
template<class Grid>
void InitializeHexGridData(Grid* grid) {
    grid->m_pData = nullptr;
    grid->m_i2Dims.set(0, 0);
}

// Linux XP2 template HexGrid.detach
// Linux XP2 RVA 0x2d075f0
// Linux XP2 RVA 0x2d1b620
// Linux XP2 RVA 0x2d1cf80
template<class Grid>
void ReleaseHexGridData(Grid* grid) {
    grid->m_pData = nullptr;
    grid->m_i2Dims.set(0, 0);
}

// Linux XP2 template HexGrid.release
// Linux XP2 RVA 0x2d07550
// Linux XP2 RVA 0x2d1b5b0
// Linux XP2 RVA 0x2d1cf00
template<class Grid, class Allocator>
void ReleaseHexGridData(Grid* grid, Allocator alloc) {
    alloc.LocalFree(grid->m_pData);
    grid->m_pData = nullptr;
    grid->m_i2Dims.set(0, 0);
}

// Linux XP2 template HexGrid.bind
// Linux XP2 RVA 0x2d07610
// Linux XP2 RVA 0x2d1b640
// Linux XP2 RVA 0x2d1cfa0
template<class Grid>
void InitializeHexGridData(Grid* grid, FGXInt2 dims, const typename Grid::DATA_T& value,
                           typename Grid::DATA_T* data) {
    C6_ASSERT(c6v::is_trivially_copyable_v<typename Grid::DATA_T>);
    grid->m_i2Dims = dims;
    grid->m_pData = data;
    const int count = dims.i * dims.j;
    for (int i = 0; i < count; ++i) {
        ::new (static_cast<void*>(grid->m_pData + i)) typename Grid::DATA_T(value);
    }
}

// Linux XP2 template HexGrid.allocate
// Linux XP2 RVA 0x2d075a0
// Linux XP2 RVA 0x2d1b5e0
// Linux XP2 RVA 0x2d1cf30
template<class Grid, class Allocator>
void InitializeHexGridData(Grid* grid, FGXInt2 dims, const typename Grid::DATA_T& value,
                           Allocator alloc) {
    using T = typename Grid::DATA_T;
    const auto bytes = std::size_t(dims.i) * dims.j * sizeof(T);
    auto* data = static_cast<T*>(alloc.LocalAlloc(bytes, alignof(T)));
    InitializeHexGridData<Grid>(grid, dims, value, data);
}

} // namespace Hex
