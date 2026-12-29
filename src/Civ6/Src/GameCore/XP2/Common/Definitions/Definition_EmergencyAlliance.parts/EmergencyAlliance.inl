#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.h"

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

// Linux XP2 RVA 0x203bb60
inline uint32 EmergencyAlliance::GetEmergencyTypeHash() const {
    return m_EmergencyTypeHash;
}

// Linux XP2 RVA 0x21d6950
inline uint32 EmergencyAlliance::GetGoalTriggerHash() const {
    return m_GoalTriggerHash;
}

// Linux XP2 RVA 0x2938c00
inline int32 EmergencyAlliance::GetLockoutTime() const {
    return m_LockoutTime;
}

} // namespace GameCore::Definition
