#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2704970
inline int32 District::GetTravelTime() const {
    return m_TravelTime;
}

} // namespace GameCore::Definition
