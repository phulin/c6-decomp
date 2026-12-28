#pragma once
#include "GameCore/Congress/ResolutionProjectTarget.hpp"
namespace GameCore::Congress {
inline void ResolutionProjectTarget::SubmitTarget(PlayerTypes player, const ProjectTypes& target) {
    m_chosenTargets[static_cast<size_t>(player)] = target;
}
}
namespace GameCore::Congress {
inline uint ResolutionProjectTarget::GetFinalTargetIndex() const {
    return static_cast<uint>(m_project);
}
}
