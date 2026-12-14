#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

namespace GameCore::Player {

class ChopFeatureBehavior {
public:
    // XP2 declaration 0x2b35a90
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
private:
    GameCore::FeatureTypes m_eFeatureType;  // 0x0
    bool m_bBan;  // 0x4
    GameCore::YieldTypes m_eYield;  // 0x8
    int m_iAmount;  // 0xc
};

} // namespace GameCore::Player
