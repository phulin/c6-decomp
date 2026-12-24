#pragma once

#include "GameCore/Player/Districts.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x20bd0a0
inline const Districts::DistrictList & Districts::GetList() const {
    return m_kDistricts;
}

} // namespace GameCore::Player
