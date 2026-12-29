#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Damage.h"

// Linux XP2 RVA 0x2974a70
inline int32 GameCore::Definition::RandomEvent_Damage::GetPercentage() const {
    return m_Percentage;
}

// Linux XP2 RVA 0x2dd94d0
inline int32 GameCore::Definition::RandomEvent_Damage::GetExtraRangePercentage() const {
    return m_ExtraRangePercentage;
}

// Linux XP2 RVA 0x2974a30
inline GameCore::Optional<int> GameCore::Definition::RandomEvent_Damage::GetMinTurn() const {
    return m_MinTurn;
}

// Linux XP2 RVA 0x2974a50
inline GameCore::Optional<int> GameCore::Definition::RandomEvent_Damage::GetMaxTurn() const {
    return m_MaxTurn;
}

// Linux XP2 RVA 0x2974a80
inline GameCore::Optional<int> GameCore::Definition::RandomEvent_Damage::GetCoastalLowlandPercentage() const {
    return m_CoastalLowlandPercentage;
}

// Linux XP2 RVA 0x2974aa0
inline uint32 GameCore::Definition::RandomEvent_Damage::GetCollectionIndex() const {
    return m_CollectionIndex;
}
