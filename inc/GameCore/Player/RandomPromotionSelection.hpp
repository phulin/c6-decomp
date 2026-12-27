#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/UnitPromotionTypes.hpp"

namespace GameCore::Player {

class RandomPromotionSelection {
public:
    GameCore::UnitPromotionTypes m_ePromotion;
    int m_iTimesSelected;
    // XP2 declaration 0x2ba86d0
    AutoVariableString toString() const;
};

} // namespace GameCore::Player
