#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Rules::Units::Shared {

class Instance {
public:
    // XP2 declaration 0x26ae910
    Instance();
    // XP2 declaration 0x26ae920
    bool AreSameOrReplacement(GameCore::UnitTypes eUnit1, GameCore::UnitTypes eUnit2);
    // XP2 declaration 0x26aea30
    static int GetUnitBaseLifespan(GameCore::UnitTypes eUnitType);
    // XP2 declaration 0x26aea90
    GameCore::EraTypes GetUnitEraAvailable(GameCore::UnitTypes eUnitType) const;
};

} // namespace GameCore::Rules::Units::Shared
