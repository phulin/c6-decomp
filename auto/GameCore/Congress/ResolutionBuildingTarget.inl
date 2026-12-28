#pragma once
#include "GameCore/Congress/ResolutionBuildingTarget.hpp"
namespace GameCore::Congress {
inline void ResolutionBuildingTarget::SubmitTarget(PlayerTypes player, const BuildingTypes& target) {
    m_chosenTargets[static_cast<size_t>(player)] = target;
}
}
namespace GameCore::Congress {
inline uint ResolutionBuildingTarget::GetFinalTargetIndex() const {
    return static_cast<uint>(m_building);
}
}
