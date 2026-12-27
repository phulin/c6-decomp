#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/UnitPromotionTypes.hpp"
#include "GameCore/UnitTypes.hpp"

namespace GameCore::Player {

class BasePromotion {
public:
    GameCore::UnitTypes m_eUnit;
    GameCore::UnitPromotionTypes m_ePromotion;
    int m_iCount;
    // XP2 declaration 0x2ba8790
    AutoVariableString toString() const;
};

} // namespace GameCore::Player
