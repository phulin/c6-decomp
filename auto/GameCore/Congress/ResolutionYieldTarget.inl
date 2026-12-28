#pragma once
#include "GameCore/Congress/ResolutionYieldTarget.hpp"
namespace GameCore::Congress {
inline void ResolutionYieldTarget::SubmitTarget(PlayerTypes player, const YieldTypes& target) {
    m_chosenTargets[static_cast<size_t>(player)] = target;
}
}
namespace GameCore::Congress {
inline uint ResolutionYieldTarget::GetFinalTargetIndex() const {
    return static_cast<uint>(m_yield);
}
}
