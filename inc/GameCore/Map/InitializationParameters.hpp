#pragma once

#include "Libraries.hpp"

#include "GameCore/MapSizeTypes.hpp"

namespace GameCore::Map {

class InitializationParameters {
public:
    int m_iGridWidth;
    int m_iGridHeight;
    int m_iTopLatitude;
    int m_iBottomLatitude;
    bool m_bWrapX;
    bool m_bWrapY;
    GameCore::MapSizeTypes m_eMapSize;
    // XP2 declaration 0x29fb890
    InitializationParameters(int iGridWidth, int iGridHeight, int iTopLatitude, int iBottomLatitude, bool bWrapX, bool bWrapY, GameCore::MapSizeTypes eMapSize);
};

} // namespace GameCore::Map
