#pragma once

#include "Libraries.hpp"

#include "GameCore/EraTypes.hpp"
#include "GameCore/UnitTypes.hpp"

namespace GameCore::Rules::Units::Shared {

class Instance {
public:
    // XP2 declaration 0x26ae910
    Instance() = default;
    // XP2 declaration 0x26ae920
    bool AreSameOrReplacement(GameCore::UnitTypes eUnit1, GameCore::UnitTypes eUnit2);
    // XP2 declaration 0x26aea30
    static int GetUnitBaseLifespan(GameCore::UnitTypes eUnitType);
    // XP2 declaration 0x26aea90
    GameCore::EraTypes GetUnitEraAvailable(GameCore::UnitTypes eUnitType) const;
};

} // namespace GameCore::Rules::Units::Shared
