#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Map::Region {

class Chokepoint {
public:
    // XP2 declaration 0x2d02bd0
    ~Chokepoint();
private:
    bool m_initialized;  // 0x0
    GameCore::IDType m_id;  // 0x4
    xp2::Type<"Types::InlineVector<GameCore::PlotCoord, 2>"> m_endPoints;  // 0x8
    xp2::Type<"Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1, 0> >"> m_chokepoints;  // 0x40
    xp2::Type<"Types::InlineVector<GameCore::IDType, 2>"> m_joinedAreas;  // 0x58
};

} // namespace xp2::GameCore::Map::Region
