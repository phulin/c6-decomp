#pragma once

#include "Libraries.hpp"

#include "GameCore/MapSizeTypes.hpp"

namespace GameCore::Map::Reflection {

struct Constants1 {
    int m_iGridWidth;
    int m_iGridHeight;
    int m_iGridSize;
    int m_iTopLatitude;
    int m_iBottomLatitude;
    GameCore::MapSizeTypes m_eMapSizeType;
    bool m_bWrapX;
    bool m_bWrapY;
};

} // namespace GameCore::Map::Reflection
