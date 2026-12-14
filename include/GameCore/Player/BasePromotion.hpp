#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

namespace GameCore::Player {

class BasePromotion {
public:
    // XP2 declaration 0x2ba8790
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
private:
    GameCore::UnitTypes m_eUnit;  // 0x0
    GameCore::UnitPromotionTypes m_ePromotion;  // 0x4
    int m_iCount;  // 0x8
};

} // namespace GameCore::Player
