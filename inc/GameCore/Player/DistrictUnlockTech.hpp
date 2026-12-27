#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/DistrictTypes.hpp"
#include "GameCore/TechTypes.hpp"

namespace GameCore::Player {

struct DistrictUnlockTech {
    GameCore::DistrictTypes m_eDistrict;
    GameCore::TechTypes m_eTechnology;
    // XP2 declaration 0x2ae4970
    AutoVariableString toString() const;
    // XP2 declaration 0x2ae4630
    DistrictUnlockTech();
};

} // namespace GameCore::Player
