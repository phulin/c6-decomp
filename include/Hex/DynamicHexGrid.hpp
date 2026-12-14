#pragma once

#include "Hex/Functions.hpp"
#include "Platform/Allocator.hpp"

namespace Hex {

template<class Grid, class Allocator = Platform::HeapAllocator<0, 0>>
class DynamicHexGrid : public Grid {
public:
    using typename Grid::DATA_T;

    // Linux XP2 template DynamicHexGrid.construct
    DynamicHexGrid() {
        InitializeHexGridData(this);
        m_nAllocated = 0;
    }

    DynamicHexGrid(const DynamicHexGrid&) = delete;
    DynamicHexGrid& operator=(const DynamicHexGrid&) = delete;

    // Linux XP2 template DynamicHexGrid.resize
    void Resize(const FGXInt2& dims) {
        const int count = dims.i * dims.j;
        auto* data = this->m_pData;
        if (data && m_nAllocated >= count) {
            ReleaseHexGridData(this);
            InitializeHexGridData(this, dims, DATA_T{}, data);
        } else {
            ReleaseHexGridData(this, m_kMemHook);
            InitializeHexGridData(this, dims, DATA_T{}, m_kMemHook);
            m_nAllocated = count;
        }
    }

    // Linux XP2 template DynamicHexGrid.destroy
    ~DynamicHexGrid() {
        if (this->m_pData) ReleaseHexGridData(this, m_kMemHook);
    }

    int capacity() const { return m_nAllocated; }

private:
    Allocator m_kMemHook;
    int m_nAllocated;
};

} // namespace Hex
