#pragma once

#include "CivTech/Libs/Math/Common/Math_HexGrid.h"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVec_i.inl"
#include "CivTech/Libs/Types/Types_BaseMath.parts/TFGXInt2.inl"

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

} // namespace Hex
