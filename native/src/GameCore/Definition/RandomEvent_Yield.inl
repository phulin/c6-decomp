#pragma once

#include "GameCore/Definition/RandomEvent_Yield.hpp"

// Linux XP2 RVA 0x2974b00
inline int32 GameCore::Definition::RandomEvent_Yield::GetPercentage() const {
    return m_Percentage;
}
