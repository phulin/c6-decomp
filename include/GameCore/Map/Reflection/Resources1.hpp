#pragma once

#include "xp2/types.hpp"
#include <EASTL/vector.h>

namespace GameCore::Map::Reflection {

// Linux XP2 RVA 0x27c40b0 (implicit default constructor)
// Linux XP2 RVA 0x27c4150 (implicit destructor)
class Resources1 {
public:
    eastl::vector<int> m_aiResourceCount;  // 0x0
    eastl::vector<int> m_aiLandResourceCount;  // 0x20
};

struct Constants1 {
    int m_iGridWidth, m_iGridHeight, m_iGridSize;
    int m_iTopLatitude, m_iBottomLatitude;
    GameCore::MapSizeTypes m_eMapSizeType;
    bool m_bWrapX, m_bWrapY;
};

static_assert(sizeof(Constants1) == 28);

} // namespace GameCore::Map::Reflection
