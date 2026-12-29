#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAiInfo.h"

// Linux XP2 RVA 0x216a5e0
inline uint32 GameCore::Definition::UnitAiInfo::GetAiTypeHash() const {
    return m_AiTypeHash;
}
