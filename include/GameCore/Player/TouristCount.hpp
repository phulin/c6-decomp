#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Player {

class TouristCount {
public:
    // XP2 declaration 0x2a81ac0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;

    bool operator==(const TouristCount&) const = default;

    GameCore::PlayerTypes m_ePlayerTouristsFrom;  // 0x0
    int m_iTouristCount;  // 0x4
};

} // namespace GameCore::Player
