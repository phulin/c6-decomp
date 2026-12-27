#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/IDType.hpp"
#include "GameCore/UnitPromotionTypes.hpp"
#include "uint.hpp"

namespace GameCore::Player {

class ProposedPromotion {
public:
    GameCore::UnitPromotionTypes m_ePromotion;
    GameCore::IDType m_iUnitID;
    // XP2 declaration 0x2ba8730
    AutoVariableString toString() const;
};

} // namespace GameCore::Player
