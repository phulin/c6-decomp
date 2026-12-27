#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/Player/TouristCount.hpp"

namespace GameCore::Player {

class TourismLocation {
public:
    int m_iPlotIndex;
    int m_iLifetimeTourism;
    eastl::vector<GameCore::Player::TouristCount, eastl::allocator> m_aTouristCounts;
    // XP2 declaration 0x2a81b20
    AutoVariableString toString() const;
};

} // namespace GameCore::Player
