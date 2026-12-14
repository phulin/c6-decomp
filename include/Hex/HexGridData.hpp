#pragma once

#include "Hex/SquareGridPolicyX_OptionalWrapX.hpp"

#include <algorithm>

namespace Hex {

template<class T, class Policy = SquareGridPolicyX_OptionalWrapX>
class HexGridData : public Policy {
public:
    using DATA_T = T;

    // Linux XP2 template HexGridData.construct
    HexGridData() : m_pData(nullptr) { this->m_i2Dims.set(0, 0); }

    // Linux XP2 template HexGridData.fill
    void SetAll(const T& value) {
        std::fill_n(m_pData, size(), value);
    }

    // Linux XP2 template HexGridData.setGrid
    void SetValue(FGXInt2 pos, const T& value) {
        const auto index = this->ToIndexFromGrid(pos);
        SetValueFromIndex(index.i, index.j, value);
    }

    // Linux XP2 template HexGridData.setHex
    void SetValue(const HEXVec_i& pos, const T& value) {
        SetValue(this->ToGridFromHex(pos), value);
    }

    // Linux XP2 template HexGridData.setIndex
    void SetValueFromIndex(int i, int j, const T& value) {
        m_pData[j * this->m_i2Dims.i + i] = value;
    }

    // Linux XP2 template HexGridData.getGrid
    T& GetValue(FGXInt2 pos) const {
        const auto index = this->ToIndexFromGrid(pos);
        return GetValueFromIndex(index.i, index.j);
    }

    // Linux XP2 template HexGridData.getHex
    T& GetValue(const HEXVec_i& pos) const {
        return GetValue(this->ToGridFromHex(pos));
    }

    // Linux XP2 template HexGridData.getIndex
    T& GetValueFromIndex(int i, int j) const {
        return m_pData[j * this->m_i2Dims.i + i];
    }

    // Linear access for the splitters' row-major scans.
    std::size_t size() const { return std::size_t(this->m_i2Dims.i) * this->m_i2Dims.j; }
    T* begin() const { return m_pData; }
    T* end() const { return m_pData + size(); }
    T& operator[](std::size_t index) const { return m_pData[index]; }

    T* m_pData;
};

} // namespace Hex
