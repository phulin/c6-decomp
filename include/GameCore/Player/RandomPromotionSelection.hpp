#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

namespace GameCore::Player {

class RandomPromotionSelection {
public:
    // XP2 declaration 0x2ba86d0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
private:
    GameCore::UnitPromotionTypes m_ePromotion;  // 0x0
    int m_iTimesSelected;  // 0x4
};

} // namespace GameCore::Player
