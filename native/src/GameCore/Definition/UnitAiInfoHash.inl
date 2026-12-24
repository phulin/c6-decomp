#pragma once

#include "GameCore/Definition/UnitAiInfo.hpp"

// Linux XP2 RVA 0x216a5e0
inline uint32 GameCore::Definition::UnitAiInfo::GetAiTypeHash() const {
    return m_AiTypeHash;
}
