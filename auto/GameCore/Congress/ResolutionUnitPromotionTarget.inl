#pragma once
#include "GameCore/Congress/ResolutionUnitPromotionTarget.hpp"
namespace GameCore::Congress {
inline void ResolutionUnitPromotionTarget::SubmitTarget(PlayerTypes player, const UnitPromotionClassTypes& target) {
    m_chosenTargets[static_cast<size_t>(player)] = target;
}
}
namespace GameCore::Congress {
inline uint ResolutionUnitPromotionTarget::GetFinalTargetIndex() const {
    return static_cast<uint>(m_promotionClass);
}
}
