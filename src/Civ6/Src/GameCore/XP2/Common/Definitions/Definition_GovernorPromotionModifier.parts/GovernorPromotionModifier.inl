#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionModifier.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x242fa80
inline const GovernorPromotion* GovernorPromotionModifier::GetGovernorPromotionReference() const {
    return m_GovernorPromotionReference;
}

} // namespace GameCore::Definition
