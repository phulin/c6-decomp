#pragma once

#include "GameCore/Definition/Resource_Consumption.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x20ded40
inline int32 Resource_Consumption::GetPowerProvided() const {
    return m_PowerProvided;
}

} // namespace GameCore::Definition
