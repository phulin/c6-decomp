#pragma once
#include "GameCore/Congress/ResolutionGreatPersonClassTarget.hpp"
namespace GameCore::Congress {
inline void ResolutionGreatPersonClassTarget::SubmitTarget(PlayerTypes player, const GreatPersonClassTypes& target) {
    m_chosenTargets[static_cast<size_t>(player)] = target;
}
}
namespace GameCore::Congress {
inline uint ResolutionGreatPersonClassTarget::GetFinalTargetIndex() const {
    return static_cast<uint>(m_greatPersonClass);
}
}
