#pragma once

#include "CivTech/Libs/Math/Common/Math_HexGrid.h"
#include "CivTech/Libs/Math/Common/Math_HexGrid.parts/Functions.inl"

namespace Hex {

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
