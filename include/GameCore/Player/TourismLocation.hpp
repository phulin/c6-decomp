#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

#include "GameCore/Player/TouristCount.hpp"
#include <EASTL/vector.h>

namespace GameCore::Player {

class TourismLocation {
public:
    // XP2 declaration 0x2a81580
    TourismLocation();
    // XP2 declaration 0x2a815e0
    ~TourismLocation();
    // XP2 declaration 0x2a81b20
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x2a8edc0
    TourismLocation(GameCore::Player::TourismLocation &&);
    // XP2 declaration 0x2a8f140
    GameCore::Player::TourismLocation & operator=(GameCore::Player::TourismLocation &&);
    // XP2 declaration 0x2a98c90
    GameCore::Player::TourismLocation & operator=(const GameCore::Player::TourismLocation &);
    // XP2 declaration 0x2a98fd0
    TourismLocation(const GameCore::Player::TourismLocation &);
private:
    int m_iPlotIndex;  // 0x0
    int m_iLifetimeTourism;  // 0x4
    eastl::vector<GameCore::Player::TouristCount> m_aTouristCounts;  // 0x8
};

} // namespace GameCore::Player
