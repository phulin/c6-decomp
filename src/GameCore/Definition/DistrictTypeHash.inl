#pragma once

#include "GameCore/Definition/District.hpp"

// Linux XP2 RVA 0x1fe5b80
inline uint32 GameCore::Definition::District::GetTypeHash() const {
    return m_DistrictTypeHash;
}
