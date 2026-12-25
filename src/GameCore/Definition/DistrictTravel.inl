#pragma once

#include "GameCore/Definition/District.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2704970
inline int32 District::GetTravelTime() const {
    return m_TravelTime;
}

} // namespace GameCore::Definition
