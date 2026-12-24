#pragma once

#include "GameCore/Definition/GovernorPromotionModifier.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x242fa80
inline const GovernorPromotion* GovernorPromotionModifier::GetGovernorPromotionReference() const {
    return m_GovernorPromotionReference;
}

} // namespace GameCore::Definition
