#pragma once
#include "GameCore/Congress/ResolutionMinorCivBonusTarget.hpp"
namespace GameCore::Congress {
inline void ResolutionMinorCivBonusTarget::SubmitTarget(PlayerTypes player, const MinorCivBonusTypes& target) {
    m_chosenTargets[static_cast<size_t>(player)] = target;
}
}
namespace GameCore::Congress {
inline uint ResolutionMinorCivBonusTarget::GetFinalTargetIndex() const {
    return static_cast<uint>(m_minorCivBonus);
}
}
