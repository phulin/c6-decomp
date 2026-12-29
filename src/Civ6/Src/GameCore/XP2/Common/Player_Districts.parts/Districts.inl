#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"

namespace GameCore::Player {

// Linux XP2 RVA 0x20bd0a0
inline const Districts::DistrictList & Districts::GetList() const {
    return m_kDistricts;
}

} // namespace GameCore::Player
