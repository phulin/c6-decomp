#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/CivicTypes.hpp"
#include "GameCore/DistrictTypes.hpp"

namespace GameCore::Player {

struct DistrictUnlockCivic {
    GameCore::DistrictTypes m_eDistrict;
    GameCore::CivicTypes m_eCivic;
    // XP2 declaration 0x2ae49d0
    AutoVariableString toString() const;
    // XP2 declaration 0x2ae45d0
    DistrictUnlockCivic();
};

} // namespace GameCore::Player
