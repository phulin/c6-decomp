#pragma once
#include "GameCore/Congress/ResolutionGreatWorkObjectTarget.hpp"
namespace GameCore::Congress {
inline void ResolutionGreatWorkObjectTarget::SubmitTarget(PlayerTypes player, const GreatWorkObjectTypes& target) {
    m_chosenTargets[static_cast<size_t>(player)] = target;
}
}
namespace GameCore::Congress {
inline uint ResolutionGreatWorkObjectTarget::GetFinalTargetIndex() const {
    return static_cast<uint>(m_greatWorkObject);
}
}
