#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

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
