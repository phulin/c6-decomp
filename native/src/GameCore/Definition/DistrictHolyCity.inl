#pragma once

#include "GameCore/Definition/District.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2883220
inline bool District::IsAllowsHolyCity() const {
    return m_AllowsHolyCity;
}

} // namespace GameCore::Definition
