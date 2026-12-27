#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/DistrictTypes.hpp"
#include "uint.hpp"

namespace GameCore::Player {

struct DistrictCreateUnit {
    GameCore::DistrictTypes m_eDistrict;
    uint m_eUnitTypeHash;
    // XP2 declaration 0x2ae48b0
    AutoVariableString toString() const;
    // XP2 declaration 0x2ae4410
    DistrictCreateUnit();
};

} // namespace GameCore::Player
