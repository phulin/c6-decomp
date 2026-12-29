#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Yield.h"

// Linux XP2 RVA 0x2974b00
inline int32 GameCore::Definition::RandomEvent_Yield::GetPercentage() const {
    return m_Percentage;
}

// Linux XP2 RVA 0x2974df0
inline bool GameCore::Definition::RandomEvent_Yield::IsReplaceFeature() const {
    return m_ReplaceFeature;
}

// Linux XP2 RVA 0x2974b20
inline int32 GameCore::Definition::RandomEvent_Yield::GetAmount() const {
    return m_Amount;
}

// Linux XP2 RVA 0x2974b10
inline uint32 GameCore::Definition::RandomEvent_Yield::GetYieldTypeHash() const {
    return m_YieldTypeHash;
}

// Linux XP2 RVA 0x2974e00
inline uint32 GameCore::Definition::RandomEvent_Yield::GetFeatureTypeHash() const {
    return m_FeatureTypeHash;
}

// Linux XP2 RVA 0x2974dd0
inline GameCore::Optional<int> GameCore::Definition::RandomEvent_Yield::GetTurn() const {
    return m_Turn;
}
