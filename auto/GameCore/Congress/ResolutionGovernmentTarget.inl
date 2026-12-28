#pragma once
#include "GameCore/Congress/ResolutionGovernmentTarget.hpp"
namespace GameCore::Congress {
inline void ResolutionGovernmentTarget::SubmitTarget(PlayerTypes player, const GovernmentTypes& target) {
    m_chosenTargets[static_cast<size_t>(player)] = target;
}
}
namespace GameCore::Congress {
inline uint ResolutionGovernmentTarget::GetFinalTargetIndex() const {
    return static_cast<uint>(m_government);
}
}
