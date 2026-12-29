#pragma once

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"

namespace GameCore::Map {

// Linux XP2 RVA 0x2036a60
inline int IInstance::GetPlotCount() const {
    return m_kConstants.m_iGridSize;
}

// Linux XP2 RVA 0x2004f20
inline int IInstance::GetGridWidth() const {
    return m_kConstants.m_iGridWidth;
}

// Linux XP2 RVA 0x2a460f0
inline int IInstance::GetTopLatitude() const {
    return m_kConstants.m_iTopLatitude;
}

// Linux XP2 RVA 0x2a46100
inline int IInstance::GetBottomLatitude() const {
    return m_kConstants.m_iBottomLatitude;
}

// Linux XP2 RVA 0x2004f10
inline bool IInstance::IsWrapX() const {
    return m_kConstants.m_bWrapX;
}

// Linux XP2 RVA 0x21436d0
inline int IInstance::GetGridHeight() const {
    return m_kConstants.m_iGridHeight;
}

// Linux XP2 RVA 0x21436b0
inline int IInstance::GetPlotIndex(int iX, int iY) const {
    return iX + iY * GetGridWidth();
}

// Linux XP2 RVA 0x2166e60
inline bool IInstance::IsWrapY() const {
    return m_kConstants.m_bWrapY;
}

// Linux XP2 RVA 0x2143670
inline bool IInstance::IsPlot(int iX, int iY) const {
    return iX >= 0 && iX < GetGridWidth() && iY >= 0 && iY < GetGridHeight();
}

} // namespace GameCore::Map
