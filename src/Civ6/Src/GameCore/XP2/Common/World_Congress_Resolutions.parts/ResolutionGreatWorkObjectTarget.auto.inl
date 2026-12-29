#pragma once
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.h"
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
