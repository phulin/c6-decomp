#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Unit { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Rules::Espionage::Shared {

class Instance {
public:
    // XP2 declaration 0x26ae230
    Instance();
    // XP2 declaration 0x26ae240
    void AwardCounterYield(GameCore::Unit::Instance * pkUnit, GameCore::PlayerTypes ePlayer);
};

} // namespace GameCore::Rules::Espionage::Shared
