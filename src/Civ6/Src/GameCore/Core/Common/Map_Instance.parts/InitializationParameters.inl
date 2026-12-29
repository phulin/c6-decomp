#pragma once

#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"

namespace GameCore::Map {

// Linux XP2 RVA 0x29fb890
inline InitializationParameters::InitializationParameters(int iGridWidth, int iGridHeight, int iTopLatitude, int iBottomLatitude, bool bWrapX, bool bWrapY, GameCore::MapSizeTypes eMapSize)
    : m_iGridWidth(iGridWidth), m_iGridHeight(iGridHeight), m_iTopLatitude(iTopLatitude), m_iBottomLatitude(iBottomLatitude),
      m_bWrapX(bWrapX), m_bWrapY(bWrapY), m_eMapSize(eMapSize) {}

} // namespace GameCore::Map
