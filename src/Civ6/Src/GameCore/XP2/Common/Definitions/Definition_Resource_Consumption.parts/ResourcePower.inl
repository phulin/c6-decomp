#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Consumption.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x20ded40
inline int32 Resource_Consumption::GetPowerProvided() const {
    return m_PowerProvided;
}

} // namespace GameCore::Definition
