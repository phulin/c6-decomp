#pragma once

#include "GameCore/City/Districts.hpp"

namespace GameCore::City {

// Linux XP2 RVA 0x1fe56c0
inline const GameCore::City::Districts::DistrictIDList & Districts::GetList() const {
    return m_kDistricts;
}

} // namespace GameCore::City
