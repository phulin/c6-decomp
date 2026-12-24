#pragma once

#include "GameCore/Definition/EmergencyAlliance.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x272e8e0
inline const EmergencyBuffReferenceCollection & EmergencyAlliance::GetEffects() const {
    return m_Effects;
}

// Linux XP2 RVA 0x2038de0
inline uint32 EmergencyAlliance::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x206dd40
inline bool EmergencyAlliance::IsWarOnTarget() const {
    return m_WarOnTarget;
}

// Linux XP2 RVA 0x272e950
inline const EmergencyRewardReferenceCollection & EmergencyAlliance::GetRewards() const {
    return m_Rewards;
}

} // namespace GameCore::Definition
