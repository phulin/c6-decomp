#pragma once
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.h"
namespace GameCore::Congress {
inline void ResolutionResourceTarget::SubmitTarget(PlayerTypes player, const ResourceTypes& target) {
    m_chosenTargets[static_cast<size_t>(player)] = target;
}
}
namespace GameCore::Congress {
inline uint ResolutionResourceTarget::GetFinalTargetIndex() const {
    return static_cast<uint>(m_resource);
}
}
