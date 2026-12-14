#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

namespace GameCore::Player {

class HeroDiscoveryWeightData {
public:
    // XP2 declaration 0x269df00
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
private:
    GameCore::HeroClassTypes m_eHeroClass;  // 0x0
    int m_iWeight;  // 0x4
};

} // namespace GameCore::Player
