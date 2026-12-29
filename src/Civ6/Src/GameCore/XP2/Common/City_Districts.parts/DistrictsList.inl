#pragma once

#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"

namespace GameCore::City {

// Linux XP2 RVA 0x1fe56c0
inline const GameCore::City::Districts::DistrictIDList & Districts::GetList() const {
    return m_kDistricts;
}

} // namespace GameCore::City
