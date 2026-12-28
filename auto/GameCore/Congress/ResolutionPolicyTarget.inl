#pragma once
#include "GameCore/Congress/ResolutionPolicyTarget.hpp"
namespace GameCore::Congress {
inline void ResolutionPolicyTarget::SubmitTarget(PlayerTypes player, const PolicyTypes& target) {
    m_chosenTargets[static_cast<size_t>(player)] = target;
}
}
namespace GameCore::Congress {
inline uint ResolutionPolicyTarget::GetFinalTargetIndex() const {
    return static_cast<uint>(m_policy);
}
}
