#pragma once
#include "GameCore/Congress/ResolutionPlayerTarget.hpp"
namespace GameCore::Congress {
inline void ResolutionPlayerTarget::SubmitTarget(PlayerTypes player, const PlayerTypes& target) {
    m_chosenTargets[static_cast<size_t>(player)] = target;
}
}
namespace GameCore::Congress {
inline uint ResolutionPlayerTarget::GetFinalTargetIndex() const {
    return static_cast<uint>(m_player);
}
}
