#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Consumption.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x20e0290
inline bool Resource_Consumption::IsAccumulate() const {
    return m_Accumulate;
}

// Linux XP2 RVA 0x2b74a60
inline int32 Resource_Consumption::GetBaseExtractionRate() const {
    return m_BaseExtractionRate;
}

// Linux XP2 RVA 0x21d5f90
inline int32 Resource_Consumption::GetImprovedExtractionRate() const {
    return m_ImprovedExtractionRate;
}

} // namespace GameCore::Definition
