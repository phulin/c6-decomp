#pragma once
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.h"
namespace GameCore::Congress {
inline void ResolutionGovernorTarget::SubmitTarget(PlayerTypes player, const GovernorTypes& target) {
    m_chosenTargets[static_cast<size_t>(player)] = target;
}
}
namespace GameCore::Congress {
inline uint ResolutionGovernorTarget::GetFinalTargetIndex() const {
    return static_cast<uint>(m_governor);
}
}
