#pragma once
#include "GameCore/Congress/ResolutionFeatureTarget.hpp"
namespace GameCore::Congress {
inline void ResolutionFeatureTarget::SubmitTarget(PlayerTypes player, const FeatureTypes& target) {
    m_chosenTargets[static_cast<size_t>(player)] = target;
}
}
namespace GameCore::Congress {
inline uint ResolutionFeatureTarget::GetFinalTargetIndex() const {
    return static_cast<uint>(m_Feature);
}
}
