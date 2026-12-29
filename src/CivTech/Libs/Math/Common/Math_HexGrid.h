#pragma once

#include "Reconstruction/inc/Libraries.hpp"

struct HEXVec_i;

#include "CivTech/Libs/Types/Types_BaseMath.h"

namespace Hex {

template<class T, class GRID_POLICY_T>
struct HexGridData : public GRID_POLICY_T {
    using DATA_T = T;
    T * m_pData;
    // XP2 declaration 0x2d07490
    // XP2 declaration 0x2d1b570
    // XP2 declaration 0x2d1cec0
    HexGridData();
    HexGridData(T *, FGXInt2);
    void Reset(T *, FGXInt2);
    // XP2 declaration 0x2d085b0
    // XP2 declaration 0x2d1b2e0
    // XP2 declaration 0x2d1de80
    T & GetValueFromIndex(int i, int j) const;
    // XP2 declaration 0x2d08590
    // XP2 declaration 0x2d1b280
    // XP2 declaration 0x2d1ddd0
    T & GetValue(FGXInt2 i2Pos) const;
    // XP2 declaration 0x2d085c0
    // XP2 declaration 0x2d1ddf0
    T & GetValue(const HEXVec_i & hiPos) const;
    // XP2 declaration 0x2d08450
    // XP2 declaration 0x2d1de60
    void SetValueFromIndex(const int i, const int j, const T & kVal);
    // XP2 declaration 0x2d083e0
    // XP2 declaration 0x2d1dee0
    void SetValue(FGXInt2 i2Pos, const T & kVal);
    // XP2 declaration 0x2d1dd90
    void SetValue(const HEXVec_i & hiPos, const T & kVal);
    // XP2 declaration 0x2d07770
    // XP2 declaration 0x2d1d060
    void SetAll(const T & kVal);
};

struct GridPolicy_Base {
    FGXInt2 m_i2Dims;
    // XP2 declaration 0x2d08470
    FGXInt2 GetDims() const;
    // XP2 declaration 0x2d08570
    bool IsIndexValid(const FGXInt2 & i2Index) const;
};

} // namespace Hex

struct HEXVec_i;

namespace Hex {

struct SquareGridPolicyX_OptionalWrapX : public ::Hex::GridPolicy_Base {
private:
    bool m_bWrapX;
public:
    // XP2 declaration 0x2d074d0
    SquareGridPolicyX_OptionalWrapX();
    // XP2 declaration 0x2d083a0
    HEXVec_i ToHexFromGrid(FGXInt2 i2Pos) const;
    // XP2 declaration 0x2d08540
    FGXInt2 ToGridFromHex(const HEXVec_i hiPos) const;
    // XP2 declaration 0x2d08480
    FGXInt2 ToIndexFromHex(const HEXVec_i hiPos) const;
    // XP2 declaration 0x2d08410
    FGXInt2 ToIndexFromGrid(FGXInt2 i2Grid) const;
    // XP2 declaration 0x2d09260
    bool IsPositionValid(const HEXVec_i & hiPos) const;
    // XP2 declaration 0x2d084c0
    bool IsPositionValid(const FGXInt2 & i2Pos) const;
    // XP2 declaration 0x2d073c0
    void SetWrapX(bool bWrapX);
    bool GetWrapX() const;
};

template<class HEX_GRID, class MEM_HOOK>
class DynamicHexGrid : public HEX_GRID {
public:
    using DATA_T = typename HEX_GRID::DATA_T;
private:
    MEM_HOOK m_kMemHook;
    int m_nAllocated;
public:
    // XP2 declaration 0x2d07250
    // XP2 declaration 0x2d1b190
    // XP2 declaration 0x2d1cce0
    DynamicHexGrid();
    DynamicHexGrid(const FGXInt2 &, MEM_HOOK);
    // XP2 declaration 0x2d07450
    // XP2 declaration 0x2d1b530
    // XP2 declaration 0x2d1ce80
    ~DynamicHexGrid();
    void SetMemHook(MEM_HOOK);
    // XP2 declaration 0x2d07300
    // XP2 declaration 0x2d1b1c0
    // XP2 declaration 0x2d1cd40
    void Resize(const FGXInt2 & i2Dims);
    void Destroy();
};

} // namespace Hex

#include "CivTech/Libs/Math/Common/Math_Hex.h"

namespace Hex {

// Linux XP2 template HexGridData.construct
// Linux XP2 RVA 0x2d07490
// Linux XP2 RVA 0x2d1b570
// Linux XP2 RVA 0x2d1cec0
template<class T, class P>
HexGridData<T, P>::HexGridData() : m_pData(nullptr) {
    this->m_i2Dims.set(0, 0);
}

// Linux XP2 template HexGridData.fill
// Linux XP2 RVA 0x2d07770
// Linux XP2 RVA 0x2d1d060
template<class T, class P>
void HexGridData<T, P>::SetAll(const T& value) {
    T* const end = m_pData + this->m_i2Dims.i * this->m_i2Dims.j;
    for (T* it = m_pData; it != end; ++it) *it = value;
}

// Linux XP2 template HexGridData.setGrid
// Linux XP2 RVA 0x2d083e0
// Linux XP2 RVA 0x2d1dee0
template<class T, class P>
void HexGridData<T, P>::SetValue(FGXInt2 pos, const T& value) {
    const auto index = this->ToIndexFromGrid(pos);
    SetValueFromIndex(index.i, index.j, value);
}

// Linux XP2 template HexGridData.setHex
// Linux XP2 RVA 0x2d1dd90
template<class T, class P>
void HexGridData<T, P>::SetValue(const HEXVec_i& pos, const T& value) {
    SetValue(this->ToGridFromHex(pos), value);
}

// Linux XP2 template HexGridData.setIndex
// Linux XP2 RVA 0x2d08450
// Linux XP2 RVA 0x2d1de60
template<class T, class P>
void HexGridData<T, P>::SetValueFromIndex(int i, int j, const T& value) {
    m_pData[j * this->m_i2Dims.i + i] = value;
}

// Linux XP2 template HexGridData.getGrid
// Linux XP2 RVA 0x2d08590
// Linux XP2 RVA 0x2d1b280
// Linux XP2 RVA 0x2d1ddd0
template<class T, class P>
T& HexGridData<T, P>::GetValue(FGXInt2 pos) const {
    const auto index = this->ToIndexFromGrid(pos);
    return GetValueFromIndex(index.i, index.j);
}

// Linux XP2 template HexGridData.getHex
// Linux XP2 RVA 0x2d085c0
// Linux XP2 RVA 0x2d1ddf0
template<class T, class P>
T& HexGridData<T, P>::GetValue(const HEXVec_i& pos) const {
    return GetValue(this->ToGridFromHex(pos));
}

// Linux XP2 template HexGridData.getIndex
// Linux XP2 RVA 0x2d085b0
// Linux XP2 RVA 0x2d1b2e0
// Linux XP2 RVA 0x2d1de80
template<class T, class P>
T& HexGridData<T, P>::GetValueFromIndex(int i, int j) const {
    return m_pData[j * this->m_i2Dims.i + i];
}

inline FGXInt2 GridPolicy_Base::GetDims() const { return m_i2Dims; }
}
namespace Hex {
inline bool GridPolicy_Base::IsIndexValid(const FGXInt2 & index) const {
    if (index.i < 0 || index.i >= m_i2Dims.i || index.j < 0 || index.j >= m_i2Dims.j) return false;
    return true;
}
}

// Linux XP2 RVA 0x2d073c0
inline void Hex::SquareGridPolicyX_OptionalWrapX::SetWrapX(bool bWrapX) {
    this->m_bWrapX = bWrapX;
}

inline FGXInt2 Hex::SquareGridPolicyX_OptionalWrapX::ToGridFromHex(const HEXVec_i pos) const {
    HEXVec_i grid(pos);
    grid.i = int(unsigned(grid.i) + unsigned(grid.j >> 1));
    return {grid.i, grid.j};
}
namespace Hex {
inline SquareGridPolicyX_OptionalWrapX::SquareGridPolicyX_OptionalWrapX()
    : m_bWrapX(false) {}
}
namespace Hex {
inline HEXVec_i SquareGridPolicyX_OptionalWrapX::ToHexFromGrid(FGXInt2 pos) const {
    HEXVec_i hex(int(unsigned(pos.i) - unsigned(pos.j >> 1)), pos.j);
    return HEXVec_i(hex.i, hex.j);
}
}
namespace Hex {
inline bool SquareGridPolicyX_OptionalWrapX::IsPositionValid(const FGXInt2 & pos) const {
    return IsIndexValid(ToIndexFromGrid(pos));
}
}
namespace Hex {
inline bool SquareGridPolicyX_OptionalWrapX::IsPositionValid(const HEXVec_i & pos) const {
    return IsIndexValid(ToIndexFromHex(pos));
}
}
inline FGXInt2 Hex::SquareGridPolicyX_OptionalWrapX::ToIndexFromHex(const HEXVec_i pos) const {
    return ToIndexFromGrid(ToGridFromHex(pos));
}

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

// Linux XP2 template DynamicHexGrid.construct
// Linux XP2 RVA 0x2d07250
// Linux XP2 RVA 0x2d1b190
// Linux XP2 RVA 0x2d1cce0
template<class G, class A>
DynamicHexGrid<G, A>::DynamicHexGrid() {
    InitializeHexGridData(this);
    m_nAllocated = 0;
}

// Linux XP2 template DynamicHexGrid.resize
// Linux XP2 RVA 0x2d07300
// Linux XP2 RVA 0x2d1b1c0
// Linux XP2 RVA 0x2d1cd40
template<class G, class A>
void DynamicHexGrid<G, A>::Resize(const FGXInt2& dims) {
    auto* data = this->m_pData;
    if (!data || m_nAllocated < dims.i * dims.j) {
        ReleaseHexGridData(this, m_kMemHook);
        InitializeHexGridData(this, dims, DATA_T{}, m_kMemHook);
        m_nAllocated = dims.i * dims.j;
    } else {
        ReleaseHexGridData(this);
        InitializeHexGridData(this, dims, DATA_T{}, data);
    }
}

// Linux XP2 template DynamicHexGrid.destroy
// Linux XP2 RVA 0x2d07450
// Linux XP2 RVA 0x2d1b530
// Linux XP2 RVA 0x2d1ce80
template<class G, class A>
DynamicHexGrid<G, A>::~DynamicHexGrid() {
    if (this->m_pData) ReleaseHexGridData(this, m_kMemHook);
}

} // namespace Hex

namespace Hex {

// Linux XP2 RVA 0x2d08410
inline FGXInt2 SquareGridPolicyX_OptionalWrapX::ToIndexFromGrid(FGXInt2 pos) const {
    if (m_bWrapX) {
        while (pos.i < 0) {
            pos.i += m_i2Dims.i << 4;
        }
        pos.i %= m_i2Dims.i;
    }
    return pos;
}

} // namespace Hex
