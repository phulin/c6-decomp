#pragma once

#include "xp2/types.hpp"
#include <vector>

namespace GameCore::UnitAbility::Reflection {

class Variants1 {
public:
    // XP2 declaration 0x27f4630
    ~Variants1();
    // XP2 declaration 0x27fb120
    Variants1();
    // XP2 declaration 0x27fb130
    GameCore::UnitAbility::Reflection::Variants1 & operator=(const GameCore::UnitAbility::Reflection::Variants1 &);
private:
    std::vector<GameCore::UnitAbilityTypes> m_aAbilities;  // 0x0
};

} // namespace GameCore::UnitAbility::Reflection
