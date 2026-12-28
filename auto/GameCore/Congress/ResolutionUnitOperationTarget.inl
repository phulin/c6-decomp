#pragma once
#include "GameCore/Congress/ResolutionUnitOperationTarget.hpp"
namespace GameCore::Congress {
inline void ResolutionUnitOperationTarget::SubmitTarget(PlayerTypes player, const UnitOperationTypes& target) {
    m_chosenTargets[static_cast<size_t>(player)] = target;
}
}
namespace GameCore::Congress {
inline uint ResolutionUnitOperationTarget::GetFinalTargetIndex() const {
    return static_cast<uint>(m_Operation);
}
}
