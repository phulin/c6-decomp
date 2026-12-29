#pragma once
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.h"
namespace GameCore::Congress {
inline void ResolutionDistrictTarget::SubmitTarget(PlayerTypes player, const DistrictTypes& target) {
    m_chosenTargets[static_cast<size_t>(player)] = target;
}
}
namespace GameCore::Congress {
inline uint ResolutionDistrictTarget::GetFinalTargetIndex() const {
    return static_cast<uint>(m_district);
}
}
